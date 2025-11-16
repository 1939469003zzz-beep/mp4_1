#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QAudioOutput>
#include <QSlider>
#include <QPushButton>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QTime>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void openFile();
    void playVideo();
    void pauseVideo();
    void stopVideo();
    void seekForward();
    void seekBackward();
    void setPosition(int position);
    void setVolume(int volume);
    void updatePosition(qint64 position);
    void updateDuration(qint64 duration);
    void handlePlayerStateChanged(QMediaPlayer::PlaybackState state);
    void handlePlayerError(QMediaPlayer::Error error, const QString &errorString);

private:
    void createUI();
    void setupConnections();
    void updatePlayButton();

    // 多媒体组件
    QMediaPlayer *m_player;
    QVideoWidget *m_videoWidget;
    QAudioOutput *m_audioOutput;

    // 界面组件
    QSlider *m_positionSlider;
    QSlider *m_volumeSlider;
    QPushButton *m_playButton;
    QPushButton *m_pauseButton;
    QPushButton *m_stopButton;
    QPushButton *m_openButton;
    QPushButton *m_forwardButton;
    QPushButton *m_backwardButton;
    QLabel *m_positionLabel;
    QLabel *m_durationLabel;
    QLabel *m_statusLabel;

    bool m_isSeekable;
};

#endif // MAINWINDOW_H
