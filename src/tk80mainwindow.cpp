#include "ui_tk80mainwindow.h"
#include "tk80mainwindow.h"
#include <math.h>

TK80MainWindow *TK80MainWindow::m_this = 0;

TK80MainWindow::TK80MainWindow(QWidget * parent)
    :QMainWindow(parent)
    , ui(new Ui::TK80MainWindow)
    , m_timer(0L)
{
    m_this = this;
    ui->setupUi(this);
    m_speed = new QLabel(this);
    m_speed->setText("0");
    ui->statusBar->addWidget(m_speed);
    connect(&m_tm, SIGNAL(timeout()), this, SLOT(TimeOut()));
    m_tm.start(1000);

    m_power = new QAction(this);
    m_power->setCheckable (true);
    m_power->setIconVisibleInMenu(true);

    m_power->setIcon(QIcon(":/images/power"));
    ui->mainToolBar->addAction(m_power);
    connect(m_power, SIGNAL(toggled(bool)),ui->centralWidget, SLOT(setPower(bool)));

    m_mhzControl = new QDoubleSpinBox(this);
    m_mhzControl->setDecimals(3);
    m_mhzControl->setRange(0.0, 100.0);
    m_mhzControl->setSingleStep(0.001);
    m_mhzControl->setSuffix(QStringLiteral(" MHz"));
    m_mhzControl->setSpecialValueText(QStringLiteral("unlimited"));
    m_mhzControl->setToolTip(QStringLiteral(
        "Z80 clock limit in MHz; 0 means unlimited"));
    ui->statusBar->addPermanentWidget(m_mhzControl);

    connect(m_mhzControl,
            qOverload<double>(&QDoubleSpinBox::valueChanged),
            this,
            &TK80MainWindow::SpeedChanged);
    connect(ui->action_SRAM,SIGNAL(triggered()),&ui->centralWidget->m_mpu,SLOT(onsram()));
    connect(ui->action_ROM,SIGNAL(triggered()),&ui->centralWidget->m_mpu,SLOT(onrom()));
    connect(ui->action_EEPROM,SIGNAL(triggered()),&ui->centralWidget->m_mpu,SLOT(oneeprom()));
  //  connect(ui->centralWidget,SIGNAL(moveSpeed(void)),this,SLOT(Speed(void)));
    m_mhzControl->setValue(2.048);

    ui->centralWidget->update();

}

TK80MainWindow::~TK80MainWindow()
{
    ui->centralWidget->setPower(false);
    delete ui;

    delete m_mhzControl;
    delete m_power;
    delete m_speed;
}

QToolBar *TK80MainWindow::getToolBar(void)
{
    return ui->mainToolBar;
}


void TK80MainWindow::TimeOut()
{
    const auto& cpu = ui->centralWidget->m_cpu;
    const double measuredMHz = cpu.mhz();
    const double targetMHz = cpu.targetMHz();
    const QString targetText = targetMHz == 0.0
        ? QStringLiteral("unlimited")
        : QStringLiteral("%1 MHz").arg(targetMHz, 0, 'f', 3);

    m_speed->setText(
        QStringLiteral("CPU: %1 MHz / target %2 / %3 inst/s")
            .arg(measuredMHz, 0, 'f', 3)
            .arg(targetText)
            .arg(cpu.instsec()));
}

void TK80MainWindow::SpeedChanged(double mhz)
{
    if (!ui->centralWidget->m_cpu.setMHz(mhz)) {
        m_mhzControl->setValue(ui->centralWidget->m_cpu.targetMHz());
    }
    TimeOut();
}
