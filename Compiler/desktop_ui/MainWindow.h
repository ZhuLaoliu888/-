#pragma once

#include <QMainWindow>
#include <QProcess>
#include <QString>

class QPlainTextEdit;
class QPushButton;
class QCheckBox;
class QLineEdit;
class QProcess;
class QAction;
class QToolBar;
class QLabel;
class QTabWidget;
class QListWidget;
class QSplitter;
class QFrame;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void chooseFile();
    void runCompiler();
    void runCompilerWithArgs(const QStringList& extraArgs);
    void readStdout();
    void readStderr();
    void processFinished(int exitCode, QProcess::ExitStatus status);
    void openFile();
    void saveFile();
    void runFromToolbar();
    void showOptionsDialog();
    void onLex();
    void onParse();
    void onSemantic();
    void onOptimize();
    void onCodegen();
    void onShowSymTable();

private:
    QLineEdit* m_fileLine;
    QPushButton* m_chooseBtn;
    // QPushButton* m_runBtn; // Commented out as per the goal
    QPlainTextEdit* m_inputEdit;
    QPlainTextEdit* m_outputEdit;
    QCheckBox* m_cbTokens;
    QCheckBox* m_cbQuads;
    QCheckBox* m_cbCode;
    QProcess* m_proc;
    QWidget* m_actionBar;
    QPushButton* m_btnLex;
    QPushButton* m_btnParse;
    QPushButton* m_btnSemantic;
    QPushButton* m_btnOptimize;
    QPushButton* m_btnCodegen;
    QTabWidget* m_tabs;
    QString m_tempFile;
    QAction* m_actionOpen;
    QAction* m_actionSave;
    QAction* m_actionRun;
    QAction* m_actionExit;
    QLabel* m_statusLabel;
    QPushButton* m_statusRunBtn;
    QPushButton* m_startBtn;
    QPushButton* m_exitBtn;
    // extra phase control
    QPushButton* m_btnShowSymbolTable;
    QListWidget* m_fileList;
    QSplitter* m_mainSplitter;
    QFrame* m_editorFrame;
    // helper
    QString ensureSourceFromInput();
    // track last requested action for showing output dialogs
    QString m_lastRequestedAction;
};
