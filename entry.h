#ifndef ENTRY_H
#define ENTRY_H

#include <QWidget>
#include "dashboard.h"

QT_BEGIN_NAMESPACE
namespace Ui
{
class Entry;
}
QT_END_NAMESPACE

class Entry : public QWidget
{
    Q_OBJECT

  public:
    Entry(QWidget *parent = nullptr);
    ~Entry();

  private:
    Ui::Entry *ui;
    Dashboard *dashboard;
  private slots:
    void onLoginButtonClicked();
    void onRegisterButtonClicked();
};
#endif // ENTRY_H
