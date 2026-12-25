#pragma once

#include <QMainWindow>
#include <QProcess>

class QLineEdit;
class QComboBox;
class QCheckBox;
class QPushButton;
class QPlainTextEdit;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onBrowseProton();
    void onProtonChanged(const QString &text);
    void onUseWineToggled(bool checked);
    void onRunClicked();
    void onStopClicked();
    void onSendInput();

    void onProcessOutput();
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);

private:
    void setupUi();
    void loadSettings();
    void saveSettings();

    void scanProtonVersions();
    QString findLatestProton() const;
    QString getProtonVersionString(const QString &protonPath) const;
    QString selectedProtonPath() const;

    QString findRepoRoot() const;
    QString findTruckersMpCli() const;
    QString configFilePath() const;

    void backupLibraryFolders();
    void restoreLibraryFolders();

    void appendLog(const QString &text);
    void setRunningState(bool running);

    // Шапка
    QLabel *m_logoLabel = nullptr;

    // Поля формы (1-в-1 как в YAD)
    QLineEdit *m_loginEdit = nullptr;
    QComboBox *m_actionCombo = nullptr;
    QCheckBox *m_skipProtonCheck = nullptr;
    QCheckBox *m_disableRuntimeCheck = nullptr;
    QCheckBox *m_withoutDiscordCheck = nullptr;
    QComboBox *m_protonCombo = nullptr;
    QPushButton *m_browseProtonBtn = nullptr;
    QLineEdit *m_protonVersionEdit = nullptr;
    QCheckBox *m_useWineCheck = nullptr;

    // Кнопки управления
    QPushButton *m_runBtn = nullptr;
    QPushButton *m_stopBtn = nullptr;
    QLabel *m_statusLabel = nullptr;

    // Консоль логов и ввод для SteamCMD
    QPlainTextEdit *m_logEdit = nullptr;
    QLineEdit *m_stdinEdit = nullptr;
    QCheckBox *m_maskInputCheck = nullptr;
    QPushButton *m_sendInputBtn = nullptr;

    QProcess *m_process = nullptr;
};
