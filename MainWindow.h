#pragma once

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QFile>
#include <QProcess>

class QLineEdit;
class QComboBox;
class QPushButton;
class QProgressBar;
class QLabel;
class QTextEdit;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void chooseFolder();
    void startDownload();
    void onReadyRead();
    void onDownloadProgress(qint64 received, qint64 total);
    void onDownloadFinished();
    void onFfmpegFinished(int exitCode, QProcess::ExitStatus status);
    void onFfmpegError(QProcess::ProcessError error);

private:
    void setBusy(bool busy);
    void appendLog(const QString &message);
    QString ffmpegPath() const;
    QString safeOutputBaseName() const;

    QNetworkAccessManager network_;
    QNetworkReply *reply_ = nullptr;
    QFile *inputFile_ = nullptr;
    QProcess *ffmpeg_ = nullptr;
    QString saveDirectory_;
    QString outputPath_;
    QString inputPath_;

    QLineEdit *urlEdit_ = nullptr;
    QLineEdit *folderEdit_ = nullptr;
    QComboBox *formatCombo_ = nullptr;
    QComboBox *qualityCombo_ = nullptr;
    QPushButton *downloadButton_ = nullptr;
    QProgressBar *progressBar_ = nullptr;
    QLabel *statusLabel_ = nullptr;
    QTextEdit *logBox_ = nullptr;
};
