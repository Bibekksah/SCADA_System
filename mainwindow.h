#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QChartView>
#include <QLineSeries>
#include <QValueAxis>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showLoginWindow();
    void on_btn_start_clicked();
    void on_btn_stop_clicked();
    void on_btn_clear_clicked();
    void on_btn_reset_clicked();
    void on_btn_acknowledge_clicked();
    void updateMachineRealTimeData();

    void on_btn_machine1_clicked();
    void on_btn_machine2_clicked();
    void on_btn_machine3_clicked();
    void on_btn_machine4_clicked();
    void on_btn_machine5_clicked();
    void resetMachineGraphs();// Enforced slot tracker

private:
    Ui::MainWindow *ui;
    QTimer *dataTimer;
    QMediaPlayer *player;
    QAudioOutput *audioOutput;

    QLineSeries *tempSeries;
    QLineSeries *pressSeries;
    QLineSeries *batterySeries;
    QLineSeries *cpuSeries;

    QChart *tempChart;
    QChart *pressureChart;               // Named uniformely here
    QChart *batteryCpuChart;

    QValueAxis *axisXTemp;    QValueAxis *axisYTemp;
    QValueAxis *axisXPress;   QValueAxis *axisYPress;
    QValueAxis *axisXBatCpu;  QValueAxis *axisYBatCpu;

    int currentTemperature = 35;
    int currentPressure = 30;
    int currentBatteryLevel = 80;
    int currentCpuUsage = 15;
    int graphTimeTickCounter = 0;
    int activeMachineID = 1;
    bool isMachineSelected = false;
    bool isUserLoggedIn = false;
    bool isAlarmMutedOrAcknowledged = false;
};
#endif // MAINWINDOW_H
