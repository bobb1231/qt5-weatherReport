#ifndef WIDGET_H
#define WIDGET_H

#include <QMenu>
#include <QWidget>
#include <QMouseEvent>
#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QLabel>
#include "citycodeutils.h"
#include "day.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Day days[7];
    QList<QLabel *> mDataList;
    QList<QLabel *> mWeekList;
    QList<QLabel *> mIconList;
    QList<QLabel *> mWeaDataList;
    QList<QLabel *> mAirqList;
    QList<QLabel *> mFxList;
    QList<QLabel *> mFlList;


    Widget(QWidget *parent = nullptr);
    ~Widget();
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event);

public slots:
    void readHttpReply(QNetworkReply *reply);
private slots:
    void on_btnSearch_clicked();

    void on_lineEditCiy_returnPressed();

private:
    Ui::Widget *ui;
    QMenu *menuQuit;
    QPoint mofset;
    QNetworkReply *replay;
    QString strUrl;
    QNetworkAccessManager *manager;
    cityCodeUtils cityCodeUtl;
    QMap<QString,QString> iconMap;
    void parseWeatherJsonData(QByteArray rawData);
    void parseWeatherJsonDataNew(QByteArray rawData);
    void updateUI();
    void drawTemHign();
    void drawTemLow();

};
#endif // WIDGET_H
