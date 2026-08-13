#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logindialog.h"
#include "machineservice.h"
#include "admindialog.h"
#include <QRandomGenerator>
#include <QUrl>
#include <QDateTime>
#include <QMessageBox>
#include <QPalette>
#include <QBrush>
#include <QImage>


// Forward declaration for phone metrics capture pipeline
// void readAndroidPhoneMetrics(bool isBluetooth, int &temp, int &battery, int &ram, int &storage, int &cpu, double &netSpeed);

// =====================================================================
// FIXED MACHINE 1, 2, 4 ORIGINAL INDUSTRIAL STANDBY GRID HTML
// =====================================================================
inline QString buildIndustrialStandbyHTML(QString title, QString description) {
    return "<div style='font-family:Arial, sans-serif; background-color:#141414; color:#ffffff; padding:12px; border-radius:4px;'> "
           "  <h2 style='text-align:center; color:#3498db; margin-top:0;'>🏭 " + title + "</h2>"
           "  <table width='100%' border='1' cellspacing='0' cellpadding='6' style='border-color:#2c3e50; background-color:#1c2833; text-align:center; font-size:13px;'>"
           "    <tr style='background-color:#2e4053; font-weight:bold; color:#f4f6f7;'>"
           "      <td width='33%'>⚙️ Machine Status</td><td width='33%'>📊 Production Monitoring</td><td width='33%'>⚡ System Utilities</td>"
           "    </tr>"
           "    <tr>"
           "      <td align='left'>line1 : STOP<br>line2 : STOP<br>line3 : STOP</td>"
           "      <td align='left'>Target: 500 units<br>Actual: --<br>Eff: --%</td>"
           "      <td align='left'>Temp: --°C<br>Pressure: -- PSI<br>Power: -- kW</td>"
           "    </tr>"
           "  </table>"
           "  <p style='text-align:center; color:#7f8c8d; margin-top:10px;'>" + description + "</p>"
           "</div>";
}

// =====================================================================
// MACHINE 3, 5 MOBILE STANDBY GRID HTML
// =====================================================================
inline QString buildMobileStandbyHTML(QString title, QString description) {
    return "<div style='font-family:Arial, sans-serif; background-color:#141414; color:#fff; padding:12px; border-radius:4px;'>"
           " <h2 style='text-align:center; color:#f1c40f; margin-top:0;'>📱 " + title + "</h2>"
           " <table width='100%' border='1' cellspacing='0' cellpadding='6' style='border-color:#2c3e50; background-color:#1c2833; text-align:center; font-size:13px;'>"
           "   <tr style='background-color:#2e4053; font-weight:bold; color:#f4f6f7;'>"
           "     <td>⚙️ Physical Thermals</td><td>📊 Core Utilization</td><td>⚡ Storage & Networks</td>"
           "   </tr>"
           "   <tr>"
           "     <td align='left'>Temperature: --<br>Battery Level: --</td>"
           "     <td align='left'>RAM Usage: --<br>CPU Usage: --</td>"
           "     <td align='left'>Storage: --<br>Net Speed: --</td>"
           "   </tr>"
           " </table>"
           " <p style='text-align:center; color:#7f8c8d; margin-top:10px;'>" + description + "</p>"
           "</div>";
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 🏭 FIXED: FULL SCREEN FACTORY FLOOR BACKGROUND IMAGE CONTROLLER
    // =====================================================================
    // 1. We apply the industrial image to the main central widget container backdrop
    this->setStyleSheet(
        "QMainWindow {"
        "   background-image: url(:/background_factory_image.jpeg);"
        "   background-position: center center;"
        "   background-repeat: no-repeat;"
        "   background-attachment: fixed;"
        "   background-size: 100% 100%;" // Forces the image to fill the entire window scale
        "   background-color: #141414;"  // Smooth dark canvas baseline fallback
        "}"
    );

    ui->centralwidget->setStyleSheet(
    "QWidget#centralwidget {"
    "   border-image: url(:/background_factory_image.jpeg) 0 0 0 0 stretch stretch;"
    "}"
);

    // Keep monitoring box readable
    ui->monitoring_box->setStyleSheet(
        "QTextBrowser {"
        "   background-color: rgba(20, 20, 20, 230);"
        "   background-image: none;"
        "   border: 2px solid #34495e;"
        "   border-radius: 6px;"
        "}"
    );
    // =====================================================================

    // 1. ALLOCATE ALL CHARTS TRACKS (Prevents Memory Segmentation Faults!)
    tempSeries = new QLineSeries(this);
    QPen tempPen;
    tempPen.setColor(QColor("#00E5FF"));  // Cyan
    tempPen.setWidth(3);
    tempSeries->setPen(tempPen);


    pressSeries = new QLineSeries(this);
    QPen pressPen;
    pressPen.setColor(QColor("#FFB300"));  // Amber
    pressPen.setWidth(3);
    pressSeries->setPen(pressPen);

    batterySeries = new QLineSeries(this);
    QPen batteryPen;
    batteryPen.setColor(QColor("#2196F3"));  // Blue
    batteryPen.setWidth(3);
    batterySeries->setPen(batteryPen);

    cpuSeries = new QLineSeries(this);
    QPen cpuPen;
    cpuPen.setColor(QColor("#00C853"));  // Green
    cpuPen.setWidth(3);
    cpuSeries->setPen(cpuPen);

    tempChart = new QChart();
    tempChart->addSeries(tempSeries);
    tempChart->setTitle("Real-Time Temperature Timeline (°C)");
    tempChart->legend()->hide();
    tempChart->setBackgroundBrush(QBrush(QColor("#078F87")));
    tempChart->setPlotAreaBackgroundVisible(true);
    tempChart->setPlotAreaBackgroundBrush(QBrush(QColor("#0B1220")));


    pressureChart = new QChart();
    pressureChart->addSeries(pressSeries);
    pressureChart->setTitle("Real-Time Pressure Tracker (PSI)");
    pressureChart->legend()->hide();
    pressureChart->setBackgroundBrush(QBrush(QColor("#078F87")));
    pressureChart->setPlotAreaBackgroundVisible(true);
    pressureChart->setPlotAreaBackgroundBrush(QBrush(QColor("#0B1220")));

    batteryCpuChart = new QChart();
    batteryCpuChart->addSeries(batterySeries);
    batteryCpuChart->addSeries(cpuSeries);
    batteryCpuChart->setTitle("Mobile Metrics Monitor: Battery (Blue) vs CPU (Green) [%]");
    batteryCpuChart->legend()->hide();
    batteryCpuChart->setBackgroundBrush(QBrush(QColor("#4C9E08")));
    batteryCpuChart->setPlotAreaBackgroundVisible(true);
    batteryCpuChart->setPlotAreaBackgroundBrush(QBrush(QColor("#0B1220")));

    axisXTemp = new QValueAxis(this);   axisYTemp = new QValueAxis(this);
    axisXPress = new QValueAxis(this);  axisYPress = new QValueAxis(this);
    axisXBatCpu = new QValueAxis(this); axisYBatCpu = new QValueAxis(this);

    axisXTemp->setRange(0, 20);    axisYTemp->setRange(20, 120);
    axisXPress->setRange(0, 20);   axisYPress->setRange(10, 60);
    axisXBatCpu->setRange(0, 20);  axisYBatCpu->setRange(0, 100);

    tempChart->addAxis(axisXTemp, Qt::AlignBottom); tempChart->addAxis(axisYTemp, Qt::AlignLeft);
    tempSeries->attachAxis(axisXTemp); tempSeries->attachAxis(axisYTemp);

    pressureChart->addAxis(axisXPress, Qt::AlignBottom); pressureChart->addAxis(axisYPress, Qt::AlignLeft);
    pressSeries->attachAxis(axisXPress); pressSeries->attachAxis(axisYPress);

    batteryCpuChart->addAxis(axisXBatCpu, Qt::AlignBottom); batteryCpuChart->addAxis(axisYBatCpu, Qt::AlignLeft);
    batterySeries->attachAxis(axisXBatCpu); batterySeries->attachAxis(axisYBatCpu);
    cpuSeries->attachAxis(axisXBatCpu); cpuSeries->attachAxis(axisYBatCpu);

    ui->chart_view_temp->setChart(tempChart);
    ui->chart_view_temp->setRenderHint(QPainter::Antialiasing);
    ui->chart_view_battery_cpu->setChart(pressureChart);
    ui->chart_view_battery_cpu->setRenderHint(QPainter::Antialiasing);

    // Allocate background thread loop clock
    dataTimer = new QTimer(this);
    connect(dataTimer, &QTimer::timeout, this, &MainWindow::updateMachineRealTimeData);

    // Allocate Sound Alert Drivers
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    player->setSource(QUrl("qrc:/beep.wav"));

    // 2. LOCK SYSTEM LAYOUT PRESENTATIONS AT STARTUP
    ui->monitoring_box->show();
    ui->monitoring_box->setHtml("<h2 style='text-align:center; color:#95a5a6; margin-top:40px;'>[ SCADA CORE: OPERATOR LOCKOUT ]</h2>");
    ui->chart_view_temp->hide(); ui->chart_view_battery_cpu->hide();

    ui->btn_machine1->setEnabled(false); ui->btn_machine2->setEnabled(false);
    ui->btn_machine3->setEnabled(false); ui->btn_machine4->setEnabled(false); ui->btn_machine5->setEnabled(false);
    ui->btn_start->setEnabled(false); ui->btn_stop->setEnabled(false);
    // Hide these until a machine is selected
    ui->btn_clear->hide();
    ui->btn_reset->hide();
    ui->btn_acknowledge->hide();

    // 3. CONNECT BUTTON SLOTS NATIVELY
    connect(ui->loginbutton, &QPushButton::clicked, this, &MainWindow::showLoginWindow);
    connect(ui->btn_start, &QPushButton::clicked, this, &MainWindow::on_btn_start_clicked);
    connect(ui->btn_stop, &QPushButton::clicked, this, &MainWindow::on_btn_stop_clicked);
    connect(ui->btn_clear, &QPushButton::clicked, this, &MainWindow::on_btn_clear_clicked);
    connect(ui->btn_reset, &QPushButton::clicked, this, &MainWindow::on_btn_reset_clicked);
    connect(ui->btn_acknowledge, &QPushButton::clicked, this, &MainWindow::on_btn_acknowledge_clicked);


    QPixmap background(":/image/background_factory_image.jpeg");

    background = background.scaled(
        this->size(),
        Qt::KeepAspectRatioByExpanding,
        Qt::SmoothTransformation
    );

    QPalette palette;
    palette.setBrush(QPalette::Window, background);

    this->setPalette(palette);
}

MainWindow::~MainWindow() { delete ui; }




void MainWindow::showLoginWindow() {
    LoginDialog loginModal(this);
    if (loginModal.exec() == QDialog::Accepted) {
        QString username = loginModal.getLoggedInUser();
        ui->loginbutton->setText("Active: " + username);

        // MASTER ADMINISTRATIVE MODE TRIGGER OVERLAY
        if (username == "admin") {
            isUserLoggedIn = false;
            dataTimer->stop(); player->stop();

            this->hide(); // Hide main view entirely from monitor face
            AdminDialog adminModal(this);
            adminModal.exec(); // Locks thread loop here until closed
            this->show(); // Restore main view back to desktop cleanly

            ui->loginbutton->setText("Login");
        }
        // INDEPENDENT RUNTIME OPERATOR SCADA VIEW ACCESS
        else {
            isUserLoggedIn = true; isMachineSelected = false;
            ui->btn_machine1->setEnabled(true); ui->btn_machine2->setEnabled(true);
            ui->btn_machine3->setEnabled(true); ui->btn_machine4->setEnabled(true); ui->btn_machine5->setEnabled(true);
            ui->chart_view_temp->hide(); ui->chart_view_battery_cpu->hide();
            ui->monitoring_box->setHtml("<h3>🔓 Terminal Ready</h3><p>Choose an execution machine link node on the left row.</p>");
        }
    }
}




// RESTORED INDEPENDENT INDUSTRIAL SCHEMAS OVERLAYS
void MainWindow::on_btn_machine1_clicked()
{
    isUserLoggedIn = true;
    isMachineSelected = true;
    activeMachineID = 1;

    resetMachineGraphs();

    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    // Show control buttons after machine selection
    ui->btn_clear->show();
    ui->btn_reset->show();
    ui->btn_acknowledge->show();


    ui->chart_view_temp->show();
    ui->chart_view_battery_cpu->show();
    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    ui->chart_view_temp->hide();
    ui->chart_view_battery_cpu->hide();
    ui->chart_view_battery_cpu->setChart(pressureChart);
    ui->monitoring_box->setHtml(buildIndustrialStandbyHTML("MACHINE 1 WORKSTATION", "Press START to execute basic loop parameters simulation."));
}
void MainWindow::on_btn_machine2_clicked()
{
    isUserLoggedIn = true;
    isMachineSelected = true;
    activeMachineID = 2;

    resetMachineGraphs();

    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    // Show control buttons after machine selection
    ui->btn_clear->show();
    ui->btn_reset->show();
    ui->btn_acknowledge->show();


    ui->chart_view_temp->show();
    ui->chart_view_battery_cpu->show();
    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    ui->chart_view_temp->hide();
    ui->chart_view_battery_cpu->hide();
    ui->chart_view_battery_cpu->setChart(pressureChart);
    ui->monitoring_box->setHtml(buildIndustrialStandbyHTML("MACHINE 2 (LAPTOP MONITOR)", "Press START to stream hardware temperature sensors live from Linux kernels."));
}
void MainWindow::on_btn_machine4_clicked()
{
    isUserLoggedIn = true;
    isMachineSelected = true;
    activeMachineID = 4;

    resetMachineGraphs();

    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    // Show control buttons after machine selection
    ui->btn_clear->show();
    ui->btn_reset->show();
    ui->btn_acknowledge->show();


    ui->chart_view_temp->show();
    ui->chart_view_battery_cpu->show();
    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    ui->chart_view_temp->hide();
    ui->chart_view_battery_cpu->hide();
    ui->chart_view_battery_cpu->setChart(pressureChart); ui->monitoring_box->setHtml(buildIndustrialStandbyHTML("MACHINE 4 (DATABASE LOG CORE)", "Press START to query historical log entries values computed averages."));
}

// ADVANCED MOBILE DATA SCHEMAS OVERLAYS
void MainWindow::on_btn_machine3_clicked()
{
    isUserLoggedIn = true;
    isMachineSelected = true;
    activeMachineID = 3;

    resetMachineGraphs();

    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    // Show control buttons after machine selection
    ui->btn_clear->show();
    ui->btn_reset->show();
    ui->btn_acknowledge->show();


    ui->chart_view_temp->show();
    ui->chart_view_battery_cpu->show();
    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    ui->chart_view_temp->hide();
    ui->chart_view_battery_cpu->hide();
    ui->chart_view_battery_cpu->setChart(batteryCpuChart);
    ui->monitoring_box->setHtml(buildMobileStandbyHTML("MACHINE 3 (USB SMARTPHONE LINK)", "Press START to establish Android shell bridge connection tracks over USB."));
}
void MainWindow::on_btn_machine5_clicked()
{
    isUserLoggedIn = true;
    isMachineSelected = true;
    activeMachineID = 5;

    resetMachineGraphs();

    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    // Show control buttons after machine selection
    ui->btn_clear->show();
    ui->btn_reset->show();
    ui->btn_acknowledge->show();


    ui->chart_view_temp->show();
    ui->chart_view_battery_cpu ->show();
    ui->btn_start->setEnabled(true);
    ui->btn_stop->setEnabled(true);
    ui->chart_view_temp->hide();
    ui->chart_view_battery_cpu->hide();
    ui->chart_view_battery_cpu->setChart(batteryCpuChart);
    ui->monitoring_box->setHtml(buildMobileStandbyHTML("MACHINE 5 (BLUETOOTH REMOTE STATION)", "Press START to query smartphone parameters wirelessly over paired bluetooth sockets."));
}




void MainWindow::on_btn_start_clicked() {
    if (isUserLoggedIn && isMachineSelected) {
        ui->chart_view_temp->show();
        ui->chart_view_battery_cpu->show();
        if (!dataTimer->isActive()) dataTimer->start(1500);
    }
}

void MainWindow::on_btn_stop_clicked() {

    dataTimer->stop();
    player->stop();
    ui->chart_view_temp->show(); ui->chart_view_battery_cpu->show();
}
void MainWindow::on_btn_acknowledge_clicked() {
    isAlarmMutedOrAcknowledged = true; player->stop();
}
void MainWindow::on_btn_reset_clicked() {
    currentTemperature = 35; isAlarmMutedOrAcknowledged = false; player->stop();

}
void MainWindow::on_btn_clear_clicked() {
    tempSeries->clear();
    batterySeries->clear();
    cpuSeries->clear();
    pressSeries->clear();
    graphTimeTickCounter = 0;
}
void MainWindow::resetMachineGraphs()
{
    // Stop previous machine data
    dataTimer->stop();
    player->stop();

    // Clear old graph data
    tempSeries->clear();
    pressSeries->clear();

    // Reset graph counter
    graphTimeTickCounter = 0;

    // Reset X-axis
    axisXTemp->setRange(0, 20);
    axisXPress->setRange(0, 20);

    // Keep graphs visible
    ui->chart_view_temp->show();
    ui->chart_view_battery_cpu->show();

    // Reset current values
    currentTemperature = 0;
    currentPressure = 0;

    // Reset alarm
    isAlarmMutedOrAcknowledged = false;
}



void MainWindow::updateMachineRealTimeData() {
    if (!isUserLoggedIn) return;

    // ---------------------------------------------------------------------
    // FIX: Variables initialized at the very top of the function scope
    // ---------------------------------------------------------------------
    int ramUsage = 52;
    int storageUsage = 64;
    int currentPowerUsage = 120;
    double networkSpeed = 35.5;
    QString currentTimestampStr = QDateTime::currentDateTime().toString("hh:mm:ss");

    // =====================================================================
    // CORE BRANCH A: ORIGINAL TRADITIONAL INDUSTRIAL MONITORS (1, 2, 4)
    // =====================================================================
    if (activeMachineID == 1 || activeMachineID == 2 || activeMachineID == 4) {
        if (activeMachineID == 1) {
            readMachine1Data(currentTemperature, currentPressure);
            currentPowerUsage = QRandomGenerator::global()->bounded(100, 480);
        } else if (activeMachineID == 2) {
            currentTemperature = readMachine2Temperature();
            currentPressure = QRandomGenerator::global()->bounded(25, 35);
            currentPowerUsage = QRandomGenerator::global()->bounded(150, 250);
        } else if (activeMachineID == 4) {
            currentTemperature = readMachine4Temperature();
            currentPressure = QRandomGenerator::global()->bounded(30, 42);
            currentPowerUsage = QRandomGenerator::global()->bounded(300, 450);
        }

        // Push positions onto traditional graphs and charts layout lines
        tempSeries->append(graphTimeTickCounter, currentTemperature);
        pressSeries->append(graphTimeTickCounter, currentPressure);
        graphTimeTickCounter++;

        if (graphTimeTickCounter > 20) {
            axisXTemp->setRange(graphTimeTickCounter - 20, graphTimeTickCounter);
            axisXPress->setRange(graphTimeTickCounter - 20, graphTimeTickCounter);
        }

        static int actualProduction = 0;
        actualProduction += QRandomGenerator::global()->bounded(1, 4);
        int targetProduction = 500;
        double efficiency = ((double)actualProduction / targetProduction) * 100.0;

        QString lineStatus = "<span style='color:#2ecc71;'>RUNNING</span>";
        QString alarmMessage = "System Normal - Grid Online Stable";
        QString alarmLevelTitle = "Normal";
        QString alarmBadgeColor = "#2ecc71";

        if (currentTemperature >= 90) {
            lineStatus = "<span style='color:#e74c3e; font-weight:bold;'>OVERHEAT</span>";
            alarmLevelTitle = "Critical";
            alarmMessage = "CRITICAL: Boiler Heat Limit Breached (" + QString::number(currentTemperature) + "°C)";
            alarmBadgeColor = "#e74c3c";
            if (!isAlarmMutedOrAcknowledged && player->playbackState() != QMediaPlayer::PlayingState) player->play();
        }

        // INJECT ORIGINAL INDUSTRIAL MACHINE TABLE SCHEMAS
        ui->monitoring_box->setHtml(
            "<div style='font-family:Arial, sans-serif; background-color:#141414; color:#ffffff; padding:12px; border-radius:4px;'>"
            "  <table width='100%' border='1' cellspacing='0' cellpadding='8' style='border-color:#2c3e50; background-color:#1c2833; text-align:center; font-size:13px;'>"
            "    <tr style='background-color:#2e4053; font-weight:bold; color:#f4f6f7;'>"
            "      <td width='33%'>⚙️ Machine Status</td><td width='33%'>📊 Production Monitoring</td><td width='33%'>⚡ System Utilities</td>"
            "    </tr>"
            "    <tr>"
            "      <td align='left' style='line-height:1.5;'>"
            "        <b style='color:#3498db;'>📍 MACHINE " + QString::number(activeMachineID) + " ACTIVE</b><br><br>"
            "        line1 : " + lineStatus + "<br>line2 : <span style='color:#2ecc71;'>RUNNING</span><br>line3 : <span style='color:#f1c40f;'>IDLE</span>"
            "      </td>"
            "      <td align='left' style='line-height:1.4;'>"
            "        Target : <span style='color:#f39c12;'>" + QString::number(targetProduction) + " units</span><br>"
            "        Actual : <span style='color:#2ecc71; font-weight:bold;'>" + QString::number(actualProduction) + "</span><br>"
            "        Eff &nbsp;&nbsp;&nbsp;: " + QString::number(efficiency, 'f', 1) + "%"
            "      </td>"
            "      <td align='left' style='line-height:1.4;'>"
            "        Temp &nbsp;&nbsp;&nbsp;&nbsp;: <span style='color:" + (currentTemperature >= 90 ? "#e74c3c" : "#ffffff") + "; font-weight:bold;'>" + QString::number(currentTemperature) + "°C</span><br>"
            "        Pressure : " + QString::number(currentPressure) + " PSI<br>Power &nbsp;&nbsp;&nbsp;: " + QString::number(currentPowerUsage) + " kW"
            "      </td>"
            "    </tr>"
            "  </table>"
            "  <h4 style='color:#e74c3e; margin-top:15px; margin-bottom:4px; font-weight:bold;'>⚠️ Alarm Management [" + alarmLevelTitle + "]</h4>"
            "  <div style='background-color:#000000; padding:10px; font-family:Monospace; font-size:13px; border:1px solid #444;'>"
            "    <div style='background-color:" + alarmBadgeColor + "; color:#fff; padding:4px 8px; font-weight:bold;'>[" + currentTimestampStr + "] " + alarmMessage + "</div>"
            "  </div>"
            "</div>"
        );
    }
    // =====================================================================
    // CORE BRANCH B: UPGRADED MOBILE DATA DRIVEN TIMELINES (3, 5)
    // =====================================================================
    else if (activeMachineID == 3 || activeMachineID == 5) {
        if (activeMachineID == 3) {
            readMachine3USBCableMetrics(currentTemperature, currentBatteryLevel, ramUsage, storageUsage, currentCpuUsage, networkSpeed);
        } else if (activeMachineID == 5) {
            readMachine5BluetoothMetrics(currentTemperature, currentBatteryLevel, ramUsage, storageUsage, currentCpuUsage, networkSpeed);
        }

        // DEVICE SEPARATION ALERT MONITOR HANDLER
        if (currentTemperature == -999) {
            dataTimer->stop(); player->stop();
            ui->chart_view_temp->hide(); ui->chart_view_battery_cpu->hide();
            ui->monitoring_box->setHtml(
                "<div style='font-family:Arial; padding:15px; background-color:#141414; border:2px solid #e74c3e; border-radius:4px; text-align:center;'> "
                "  <h2 style='color:#e74c3e; margin-top:0;'>⚠️ HARDWARE CONFLICT LOGGER DETECTED</h2>"
                "  <h3 style='color:#ffffff; background-color:#c0392b; padding:8px;'>DEVICE ARE NOT CONNECTED TO MACHINE</h3>"
                "  <p style='color:#bdc3c7; font-size:13px;'>The core framework has lost signal data sync over the connection interface path.</p>"
                "</div>"
            );
            return;
        }

        // Push positions onto advanced multi-series battery and cpu lines curves
        tempSeries->append(graphTimeTickCounter, currentTemperature);
        batterySeries->append(graphTimeTickCounter, currentBatteryLevel);
        cpuSeries->append(graphTimeTickCounter, currentCpuUsage);
        graphTimeTickCounter++;

        if (graphTimeTickCounter > 20) {
            axisXTemp->setRange(graphTimeTickCounter - 20, graphTimeTickCounter);
            axisXBatCpu->setRange(graphTimeTickCounter - 20, graphTimeTickCounter);
        }

        // MOBILE EXPLICIT TEMPERATURE LEVEL GRADIENTS LOOKUPS
        QString alarmMessage = "System Normal - Grid Online Stable";
        QString alarmLevelTitle = "Normal";
        QString alarmBadgeColor = "#2ecc71";
        bool triggerAudioBuzzer = false;

        if (currentTemperature >= 40 && currentTemperature < 45) { alarmLevelTitle = "Warning"; alarmMessage = "WARNING: System Thermals Elevating (" + QString::number(currentTemperature) + "°C)"; alarmBadgeColor = "#e67e22"; }
        else if (currentTemperature >= 45 && currentTemperature < 50) { alarmLevelTitle = "Critical"; alarmMessage = "CRITICAL: High Mobile Operating Temperature (" + QString::number(currentTemperature) + "°C)"; alarmBadgeColor = "#e74c3c"; triggerAudioBuzzer = true; }
        else if (currentTemperature >= 50) { alarmLevelTitle = "Overheating"; alarmMessage = "EMERGENCY: Device Overheated! Cool down loop enforced (" + QString::number(currentTemperature) + "°C)"; alarmBadgeColor = "#7b0000"; triggerAudioBuzzer = true; }

        if (triggerAudioBuzzer && !isAlarmMutedOrAcknowledged) {
            if (player->playbackState() != QMediaPlayer::PlayingState) player->play();
        } else if (!triggerAudioBuzzer) { isAlarmMutedOrAcknowledged = false; }

        QString targetDeviceHeaderStr = (activeMachineID == 5) ? "<b style='color:#9b59b6; font-size:13px;'>📍 BLUETOOTH PHONE ACTIVE</b>" : "<b style='color:#f1c40f; font-size:13px;'>📍 USB PHONE LINK ACTIVE</b>";

        // INJECT MOBILE PHONE SENSORS SPECS TABLES
        ui->monitoring_box->setHtml(
            "<div style='font-family:Arial, sans-serif; background-color:#141414; color:#ffffff; padding:12px; border-radius:4px;'>"
            "  <table width='100%' border='1' cellspacing='0' cellpadding='8' style='border-color:#2c3e50; background-color:#1c2833; text-align:center; font-size:13px;'>"
            "    <tr style='background-color:#2e4053; font-weight:bold; color:#f4f6f7;'>"
            "      <td width='33%'>⚙️ Physical Thermals</td><td width='33%'>📊 Core Utilization</td><td width='33%'>⚡ Storage & Network</td>"
            "    </tr>"
            "    <tr>"
            "      <td align='left' style='line-height:1.5;'>"
            "        " + targetDeviceHeaderStr + "<br><br>"
            "        <b>📍 Temp &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;:</b> <span style='color:" + alarmBadgeColor + "; font-weight:bold;'>" + QString::number(currentTemperature) + "°C</span><br>"
            "        🔋 Battery  : " + QString::number(currentBatteryLevel) + "%<br>"
            "       </td>"
            "       <td align='left' style='line-height:1.5;'>"
            "        🧠 RAM Use : " + QString::number(ramUsage) + "%<br>"
            "        💻 CPU Use : " + QString::number(currentCpuUsage) + "%<br>"
            "        </td>"
            "        <td align='left' style='line-height:1.5;'>"
            "        🗄️ Storage : " + QString::number(storageUsage) + "%<br>"
            "        🚀 Network : " + QString::number(networkSpeed, 'f', 1) + " Mbps <br>"
            "      ""    ""  ""  ⚠️ Alarm Management Console [" + alarmLevelTitle + "]"
            "  ""    [" + currentTimestampStr + "] " + alarmMessage + """  """);

    }
}