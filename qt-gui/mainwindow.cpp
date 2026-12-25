#include "mainwindow.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QProcessEnvironment>
#include <QPushButton>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTextCursor>
#include <QTextStream>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_process(new QProcess(this)) {
    setupUi();
    scanProtonVersions();
    loadSettings();

    m_process->setProcessChannelMode(QProcess::MergedChannels);
    connect(m_process, &QProcess::readyReadStandardOutput, this, &MainWindow::onProcessOutput);
    connect(m_process, &QProcess::finished, this, &MainWindow::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred, this, &MainWindow::onProcessError);

    setRunningState(false);
}

MainWindow::~MainWindow() {
    if (m_process->state() != QProcess::NotRunning) {
        m_process->terminate();
        if (!m_process->waitForFinished(2000)) {
            m_process->kill();
        }
    }
    saveSettings();
}

void MainWindow::setupUi() {
    setWindowTitle("TruckersMP Launcher");
    resize(740, 620);

    auto *central = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);

    // --- Шапка с логотипом ETS2 ---
    auto *headerLayout = new QHBoxLayout();
    m_logoLabel = new QLabel(central);
    const QString repoRoot = findRepoRoot();
    const QString logoPath = repoRoot + "/truckersmp_cli/themes/default/logo.png";
    if (!repoRoot.isEmpty() && QFile::exists(logoPath)) {
        QPixmap pix(logoPath);
        m_logoLabel->setPixmap(pix.scaledToHeight(48, Qt::SmoothTransformation));
    }
    auto *titleLabel = new QLabel("Управление мультиплеером Euro Truck Simulator 2", central);
    titleLabel->setStyleSheet("font-size: 11pt; font-weight: bold;");

    headerLayout->addWidget(m_logoLabel);
    headerLayout->addSpacing(8);
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    mainLayout->addLayout(headerLayout);

    // --- Форма настроек ---
    auto *formGroup = new QGroupBox("Параметры", central);
    auto *formLayout = new QFormLayout(formGroup);

    m_loginEdit = new QLineEdit(formGroup);
    m_loginEdit->setPlaceholderText("Ваш Steam Login");
    formLayout->addRow("Steam Login:", m_loginEdit);

    m_actionCombo = new QComboBox(formGroup);
    m_actionCombo->addItem("Запустить игру", "start");
    m_actionCombo->addItem("Обновить игру", "update");
    formLayout->addRow("Действие:", m_actionCombo);

    m_skipProtonCheck = new QCheckBox("Skip Proton update", formGroup);
    m_disableRuntimeCheck = new QCheckBox("Disable Steam Runtime", formGroup);
    m_withoutDiscordCheck = new QCheckBox("Without Discord IPC Bridge", formGroup);

    formLayout->addRow("", m_skipProtonCheck);
    formLayout->addRow("", m_disableRuntimeCheck);
    formLayout->addRow("", m_withoutDiscordCheck);

    // Путь к Proton + кнопка Обзор
    auto *protonRow = new QHBoxLayout();
    m_protonCombo = new QComboBox(formGroup);
    m_protonCombo->setEditable(true);
    m_protonCombo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(m_protonCombo, &QComboBox::currentTextChanged, this, &MainWindow::onProtonChanged);

    m_browseProtonBtn = new QPushButton("Обзор...", formGroup);
    connect(m_browseProtonBtn, &QPushButton::clicked, this, &MainWindow::onBrowseProton);

    protonRow->addWidget(m_protonCombo);
    protonRow->addWidget(m_browseProtonBtn);
    formLayout->addRow("Путь к Proton:", protonRow);

    // Версия Proton (только чтение)
    m_protonVersionEdit = new QLineEdit(formGroup);
    m_protonVersionEdit->setReadOnly(true);
    formLayout->addRow("Версия:", m_protonVersionEdit);

    // Wine вместо Proton
    m_useWineCheck = new QCheckBox("Использовать Wine вместо Proton", formGroup);
    connect(m_useWineCheck, &QCheckBox::toggled, this, &MainWindow::onUseWineToggled);
    formLayout->addRow("", m_useWineCheck);

    mainLayout->addWidget(formGroup);

    // --- Кнопки запуска ---
    auto *buttonsLayout = new QHBoxLayout();
    m_runBtn = new QPushButton("▶  Выполнить", central);
    m_runBtn->setMinimumHeight(36);
    m_runBtn->setStyleSheet("font-weight: bold;");

    m_stopBtn = new QPushButton("⏹  Остановить", central);
    m_stopBtn->setMinimumHeight(36);

    auto *closeBtn = new QPushButton("Закрыть", central);
    closeBtn->setMinimumHeight(36);

    connect(m_runBtn, &QPushButton::clicked, this, &MainWindow::onRunClicked);
    connect(m_stopBtn, &QPushButton::clicked, this, &MainWindow::onStopClicked);
    connect(closeBtn, &QPushButton::clicked, this, &QWidget::close);

    buttonsLayout->addWidget(m_runBtn, 2);
    buttonsLayout->addWidget(m_stopBtn, 1);
    buttonsLayout->addWidget(closeBtn, 1);
    mainLayout->addLayout(buttonsLayout);

    m_statusLabel = new QLabel("Готов к работе", central);
    mainLayout->addWidget(m_statusLabel);

    // --- Консоль логов ---
    auto *logGroup = new QGroupBox("Логи TruckersMP / SteamCMD", central);
    auto *logLayout = new QVBoxLayout(logGroup);

    m_logEdit = new QPlainTextEdit(logGroup);
    m_logEdit->setReadOnly(true);
    m_logEdit->setMaximumBlockCount(5000);
    m_logEdit->setStyleSheet("font-family: monospace; font-size: 10pt;");
    logLayout->addWidget(m_logEdit);

    auto *stdinLayout = new QHBoxLayout();
    m_stdinEdit = new QLineEdit(logGroup);
    m_stdinEdit->setPlaceholderText("Ввод пароля Steam или кода Steam Guard -> Enter");
    m_stdinEdit->setEchoMode(QLineEdit::Password);
    connect(m_stdinEdit, &QLineEdit::returnPressed, this, &MainWindow::onSendInput);

    m_maskInputCheck = new QCheckBox("Скрыть", logGroup);
    m_maskInputCheck->setChecked(true);
    connect(m_maskInputCheck, &QCheckBox::toggled, this, [this](bool checked) {
        m_stdinEdit->setEchoMode(checked ? QLineEdit::Password : QLineEdit::Normal);
    });

    m_sendInputBtn = new QPushButton("Отправить", logGroup);
    connect(m_sendInputBtn, &QPushButton::clicked, this, &MainWindow::onSendInput);

    auto *clearBtn = new QPushButton("Очистить", logGroup);
    connect(clearBtn, &QPushButton::clicked, m_logEdit, &QPlainTextEdit::clear);

    stdinLayout->addWidget(m_stdinEdit);
    stdinLayout->addWidget(m_maskInputCheck);
    stdinLayout->addWidget(m_sendInputBtn);
    stdinLayout->addWidget(clearBtn);
    logLayout->addLayout(stdinLayout);

    mainLayout->addWidget(logGroup, 1);
    setCentralWidget(central);
}

QString MainWindow::configFilePath() const {
    const QString dirPath = QDir::homePath() + "/.config/truckersmp-launcher";
    QDir().mkpath(dirPath);
    return dirPath + "/settings.conf";
}

void MainWindow::scanProtonVersions() {
    m_protonCombo->blockSignals(true);
    m_protonCombo->clear();

    const QString home = QDir::homePath();
    const QStringList searchDirs = {
        "/usr/share/steam/compatibilitytools.d",
        home + "/.steam/steam/compatibilitytools.d",
        home + "/.steam/root/compatibilitytools.d",
        home + "/.local/share/Steam/compatibilitytools.d",
        home + "/.steam/steam/steamapps/common",
        home + "/.local/share/Steam/steamapps/common"
    };

    QStringList seen;
    for (const QString &baseDir : searchDirs) {
        QDir dir(baseDir);
        if (!dir.exists()) continue;

        const QFileInfoList entries = dir.entryInfoList(
            QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name | QDir::Reversed);

        for (const QFileInfo &info : entries) {
            const QString path = info.absoluteFilePath();
            if (!QFile::exists(path + "/proton")) continue;

            const QString canonical = info.canonicalFilePath();
            if (seen.contains(canonical)) continue;
            seen.append(canonical);

            m_protonCombo->addItem(path, path);
        }
    }
    m_protonCombo->blockSignals(false);
}

QString MainWindow::findLatestProton() const {
    const QString home = QDir::homePath();
    const QStringList searchDirs = {
        "/usr/share/steam/compatibilitytools.d",
        home + "/.steam/steam/compatibilitytools.d",
        home + "/.steam/root/compatibilitytools.d",
        home + "/.local/share/Steam/compatibilitytools.d",
        home + "/.steam/steam/steamapps/common",
        home + "/.local/share/Steam/steamapps/common"
    };

    QString latestPath;
    int latestVersion = 0;
    QRegularExpression verRx(R"((\d+)\.(\d+))");

    for (const QString &baseDir : searchDirs) {
        QDir dir(baseDir);
        if (!dir.exists()) continue;

        const QFileInfoList entries = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QFileInfo &info : entries) {
            const QString path = info.absoluteFilePath();
            if (!QFile::exists(path + "/proton")) continue;

            int verNum = 0;
            QFile verFile(path + "/version");
            if (verFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                const QString firstLine = QString::fromUtf8(verFile.readLine()).trimmed();
                auto match = verRx.match(firstLine);
                if (match.hasMatch()) {
                    verNum = (match.captured(1) + match.captured(2)).toInt();
                }
            }
            if (verNum == 0) {
                auto match = verRx.match(info.fileName());
                if (match.hasMatch()) {
                    verNum = (match.captured(1) + match.captured(2)).toInt();
                }
            }
            if (verNum > latestVersion) {
                latestVersion = verNum;
                latestPath = path;
            }
        }
    }
    return latestPath;
}
QString MainWindow::getProtonVersionString(const QString &protonPath) const {
    const QString cleanPath = protonPath.trimmed();
    QDir dir(cleanPath);
    if (cleanPath.isEmpty() || !dir.exists() || !QFile::exists(cleanPath + "/proton")) {
        return "Не найдено";
    }
    const QString name = dir.dirName();
    QFile verFile(cleanPath + "/version");
    if (verFile.open
        (QIODevice::ReadOnly | QIODevice::Text)) {
        const QString firstLine = QString::fromUtf8(verFile.readLine()).trimmed();
        if (!firstLine.isEmpty()) {
            return QString("%1 %2").arg(name, firstLine);
        }
    }
    return name;
}
QString MainWindow::selectedProtonPath() const {
    return m_protonCombo->currentText().trimmed();
}
void MainWindow::loadSettings() {
    QString savedLogin;
    bool skipProton = true;
    bool disableRuntime = true;
    bool withoutDiscord = true;
    QString savedProton;
    bool useWine = false;
    QFile file(configFilePath());
    if (file.open
        (QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            const QString line = in.readLine().trimmed();
            const int eqIdx = line.indexOf('=');
            if (eqIdx <= 0) continue;
            const QString key = line.left(eqIdx).trimmed();
            QString val = line.mid(eqIdx + 1).trimmed();
            static const QRegularExpression ansiRegex(QString(QChar(27)) + R"(\[[0-9;?]*[ -/]*[@-~])");
            if (val.startsWith(QChar(39)) && val.endsWith(QChar(39)) && val.length() >= 2) {
                val = val.mid(1, val.length() - 2);
            }
            if (key == "SAVED_LOGIN") savedLogin = val;
            else if (key == "SAVED_SKIP_PROTON") skipProton = (val == "TRUE");
            else if (key == "SAVED_DISABLE_RUNTIME") disableRuntime = (val == "TRUE");
            else if (key == "SAVED_WITHOUT_DISCORD") withoutDiscord = (val == "TRUE");
            else if (key == "SAVED_PROTON_PATH") savedProton = val;
            else if (key == "SAVED_USE_WINE") useWine = (val == "TRUE");
        }
    }
    if (savedProton.isEmpty() || !QDir(savedProton).exists() || !QFile::exists(savedProton + "/proton")) {
        savedProton = findLatestProton();
    }
    m_loginEdit->setText(savedLogin);
    m_skipProtonCheck->setChecked(skipProton);
    m_disableRuntimeCheck->setChecked(disableRuntime);
    m_withoutDiscordCheck->setChecked(withoutDiscord);
    m_useWineCheck->setChecked(useWine);
    onUseWineToggled(useWine);
    if (!savedProton.isEmpty()) {
        int idx = m_protonCombo->findText(savedProton);
        if (idx >= 0) {
            m_protonCombo->setCurrentIndex(idx);
        } else {
            m_protonCombo->setCurrentText(savedProton);
        }
    }
    m_protonVersionEdit->setText(getProtonVersionString(selectedProtonPath()));
}
void MainWindow::saveSettings() {
    QString login = m_loginEdit->text().trimmed();
    login.replace('-', '_');
    m_loginEdit->setText(login);
    QFile file(configFilePath());
    if (!file.open
         (QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return;
    }
    auto toBoolStr = [](bool v) { return v ? "TRUE" : "FALSE"; };
    QTextStream out(&file);
    out << "SAVED_LOGIN='" << login << "'\n";
    out << "SAVED_SKIP_PROTON='" << toBoolStr(m_skipProtonCheck->isChecked()) << "'\n";
    out << "SAVED_DISABLE_RUNTIME='" << toBoolStr(m_disableRuntimeCheck->isChecked()) << "'\n";
    out << "SAVED_WITHOUT_DISCORD='" << toBoolStr(m_withoutDiscordCheck->isChecked()) << "'\n";
    out << "SAVED_PROTON_PATH='" << selectedProtonPath() << "'\n";
    out << "SAVED_USE_WINE='" << toBoolStr(m_useWineCheck->isChecked()) << "'\n";
}
void MainWindow::onBrowseProton() {
    const QString startDir = QDir(selectedProtonPath()).exists()
    ? selectedProtonPath()
    : QDir::homePath();
    const QString dir = QFileDialog::getExistingDirectory(
        this, "Выберите папку с Proton", startDir);
    if (dir.isEmpty()) return;
    if (!QFile::exists(dir + "/proton")) {
        QMessageBox::warning(this, "TruckersMP Launcher",
                             "В выбранной папке не найден исполняемый файл proton.");
        return;
    }
    if (m_protonCombo->findText(dir) < 0) {
        m_protonCombo->addItem(dir, dir);
    }
    m_protonCombo->setCurrentText(dir);
    m_protonVersionEdit->setText(getProtonVersionString(dir));
    saveSettings();
}
void MainWindow::onProtonChanged(const QString &text) {
    m_protonVersionEdit->setText(getProtonVersionString(text));
}
void MainWindow::onUseWineToggled(bool checked) {
    m_protonCombo->setEnabled(!checked);
    m_browseProtonBtn->setEnabled(!checked);
    m_protonVersionEdit->setEnabled(!checked);
}
QString MainWindow::findRepoRoot() const {
    QDir dir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 5; ++i) {
        if (QFile::exists(dir.filePath("truckersmp-cli"))) {
            return dir.canonicalPath();
        }
        if (!dir.cdUp()) break;
    }
    QDir cur(QDir::currentPath());
    if (QFile::exists(cur.filePath("truckersmp-cli"))) {
        return cur.canonicalPath();
    }
    return {};
}
QString MainWindow::findTruckersMpCli() const {
    const QString repoRoot = findRepoRoot();
    if (!repoRoot.isEmpty()) {
        QFileInfo fi(repoRoot + "/truckersmp-cli");
        if (fi.exists() && fi.isExecutable()) {
            return fi.canonicalFilePath();
        }
    }
    return QStandardPaths::findExecutable("truckersmp-cli");
}
void MainWindow::backupLibraryFolders() {
    const QString steamApps = QDir::homePath() + "/.local/share/Steam/steamapps";
    const QString src = steamApps + "/libraryfolders.vdf";
    const QString dst = steamApps + "/libraryfolders.vdf.backup";
    if (QFile::exists(src)) {
        QFile::remove(dst);
        if (QFile::copy(src, dst)) {
            appendLog("[INFO] Бэкап libraryfolders.vdf создан");
        }
    } else {
        appendLog("[WARN] libraryfolders.vdf не найден");
    }
}
void MainWindow::restoreLibraryFolders() {
    const QString steamApps = QDir::homePath() + "/.local/share/Steam/steamapps";
    const QString src = steamApps + "/libraryfolders.vdf.backup";
    const QString dst = steamApps + "/libraryfolders.vdf";
    if (QFile::exists(src)) {
        QFile::remove(dst);
        if (QFile::copy(src, dst)) {
            appendLog("[INFO] Бэкап libraryfolders.vdf восстановлен");
        }
    } else {
        appendLog("[WARN] Бэкап libraryfolders.vdf не найден");
    }
}
void MainWindow::onRunClicked() {
    if (m_process->state() != QProcess::NotRunning) return;
    saveSettings();
    const QString login = m_loginEdit->text().trimmed();
    if (login.isEmpty()) {
        QMessageBox::critical(this, "TruckersMP Launcher", "Steam Login не указан!");
        return;
    }
    const QString cmd = m_actionCombo->currentData().toString();
    const bool useWine = m_useWineCheck->isChecked();
    const QString protonPath = selectedProtonPath();
    if (cmd == "start") {
        if (useWine) {
            if (QStandardPaths::findExecutable("wine").isEmpty()) {
                QMessageBox::critical(this, "TruckersMP Launcher",
                                      "Wine не найден. Установите Wine.");
                return;
            }
        } else {
            if (protonPath.isEmpty() || !QDir(protonPath).exists() || !QFile::exists(protonPath + "/proton")) {
                QMessageBox::critical(this, "TruckersMP Launcher",
                                      "Выбранный Proton не найден или повреждён.");
                return;
            }
        }
    }
    const QString cliPath = findTruckersMpCli();
    if (cliPath.isEmpty()) {
        QMessageBox::critical(this, "Ошибка",
                              "Не найден исполняемый файл truckersmp-cli.");
        return;
    }
    backupLibraryFolders();
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("ENABLE_VKBASALT", "1");
    env.insert("MANGOHUD", "1");
    env.insert("MANGOHUD_CONFIG",
               "cpu_stats,cpu_temp,cpu_mhz,cpu_color=2e97cb,cpu_text=CPU,"
               "gpu_stats,gpu_temp,gpu_core_clock,gpu_mem_clock,vulkan_driver,gpu_name,"
               "gpu_color=2e9762,gpu_text=GPU,vram,vram_color=ad64c1,ram,ram_color=c26693,"
               "io_color=a491d3,frame_timing=1,frametime_color=00ff00,time,arch,wine,"
               "wine_color=eb5b5b,engine_color=eb5b5b,background_alpha=0.2,font_size=24,"
               "background_color=020202,text_color=ffffff,toggle_hud=Shift_R+F12,"
               "resolution,vkbasalt");
    const QString steamCmdConfig = QDir::homePath() + "/.local/share/truckersmp-cli/steamcmd_config";
    QDir().mkpath(steamCmdConfig);
    env.insert("STEAM_LIBRARY_PATHS", steamCmdConfig);
    if (cmd == "start") {
        env.insert("STEAMROOT", QDir::homePath() + "/.steam");
        env.insert("STEAMDATA", QDir::homePath() + "/.steam");
        if (!useWine) {
            env.insert("PROTONPATH", protonPath);
        }
    }
    m_process->setProcessEnvironment(env);
    QStringList args;
    args << cmd << "ets2mp" << "-n" << login << "-vv";
    if (m_skipProtonCheck->isChecked()) {
        args << "--skip-update-proton";
    }
    if (m_disableRuntimeCheck->isChecked()) {
        args << "--disable-steamruntime";
    }
    if (m_withoutDiscordCheck->isChecked()) {
        args << "--without-wine-discord-ipc-bridge";
    }
    if (useWine) {
        args << "--wine";
    }
    appendLog(QString("=== [%1] %2 %3 ===")
                  .arg(QDateTime::currentDateTime().toString("HH:mm:ss"),
                       cliPath,
                       args.join(' ')));
    setRunningState(true);
    m_statusLabel->setText(cmd == "update" ? "Выполняется обновление..." : "Запущена игра...");
    m_process->start(cliPath, args);
}
void MainWindow::onStopClicked() {
    if (m_process->state() != QProcess::NotRunning) {
        appendLog("\n[INFO] Остановка процесса...");
        m_process->terminate();
    }
}
void MainWindow::onSendInput() {
    if (m_process->state() == QProcess::NotRunning) return;
    const QString text = m_stdinEdit->text();
    m_process->write((text + "\n").toUtf8());
    m_logEdit->moveCursor(QTextCursor::End);
    if (m_maskInputCheck->isChecked()) {
        m_logEdit->insertPlainText("\n>>> [скрытый ввод отправлен]\n");
    } else {
        m_logEdit->insertPlainText("\n>>> " + text + "\n");
    }
    m_logEdit->moveCursor(QTextCursor::End);
    m_stdinEdit->clear();
}
void MainWindow::onProcessOutput() {
    QString text = QString::fromUtf8(m_process->readAllStandardOutput());
    if (text.isEmpty()) return;
    // Убираем ANSI escape-коды цветов и форматирования ([0m, [1m, [32m и т.д.)
    static const QRegularExpression ansiRegex(QString(QChar(27)) + R"(\[[0-9;?]*[ -/]*[@-~])");
    text.remove(ansiRegex);
    // Переводим возврат каретки \r в обычный перенос строки \n
    text.replace("\r\n", "\n");
    text.replace('\r', '\n');
    m_logEdit->moveCursor(QTextCursor::End);
    m_logEdit->insertPlainText(text);
    m_logEdit->moveCursor(QTextCursor::End);
}
void MainWindow::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus) {
    onProcessOutput();
    restoreLibraryFolders();
    setRunningState(false);
    if (exitStatus == QProcess::CrashExit) {
        m_statusLabel->setText("Процесс аварийно завершился");
        appendLog("\n[ERROR] Процесс аварийно завершился.");
    } else {
        m_statusLabel->setText(QString("Завершено (код: %1)").arg(exitCode));
        appendLog(QString("\n[INFO] Завершено с кодом %1.").arg(exitCode));
    }
}
void MainWindow::onProcessError(QProcess::ProcessError error) {
    Q_UNUSED(error);
    restoreLibraryFolders();
    setRunningState(false);
    m_statusLabel->setText("Ошибка запуска");
    appendLog("[ERROR] " + m_process->errorString());
}
void MainWindow::appendLog(const QString &text) {
    m_logEdit->appendPlainText(text);
}
void MainWindow::setRunningState(bool running) {
    m_runBtn->setEnabled(!running);
    m_stopBtn->setEnabled(running);
    m_stdinEdit->setEnabled(running);
    m_sendInputBtn->setEnabled(running);
}
