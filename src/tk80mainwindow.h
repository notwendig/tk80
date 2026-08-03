#ifndef TK80MAINWINDOW_H
#define TK80MAINWINDOW_H
#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QString>
#include <QAction>
#include <QDoubleSpinBox>

namespace Ui
{
  class TK80MainWindow;
}

class TK80MainWindow:public QMainWindow
{
Q_OBJECT
  public:
  explicit TK80MainWindow (QWidget * parent = 0);
  ~TK80MainWindow ();
  static TK80MainWindow *getInstance (void)
  {
    return m_this;
  }
  QToolBar *getToolBar (void);

private slots:
    void TimeOut (void);
    void SpeedChanged(double mhz);
    void Speed(void){};
private:

    // Interface for Protn output

  QTimer m_tm;
  Ui::TK80MainWindow * ui;
  QLabel *m_speed;
  QAction *m_power;
  unsigned long long m_timer;
  static TK80MainWindow *m_this;
  QDoubleSpinBox *m_mhzControl;
};

#endif // TK80MAINWINDOW_H
