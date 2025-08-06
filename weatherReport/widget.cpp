#include "widget.h"
#include "ui_widget.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QJsonArray>
#include <QFile>
#include <QJsonObject>
#include <QPainter>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setFont(QFont("Arial",15));
    setFixedSize(432,791);
    setWindowFlag(Qt::FramelessWindowHint);

    menuQuit = new QMenu(this);

    QAction *closeAct = new QAction(QIcon(":/icon_weather/round_close.png"), tr("退出"), this);
    menuQuit->addAction(closeAct);
    connect(menuQuit,&QMenu::triggered,this,[=]{
        this->close();
    });

    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished,[](){
        qDebug() << "manager finish";
    });
    strUrl="http://gfeljm.tianqiapi.com/api?unescape=1&version=v9&appid=25274265&appsecret=8ZTW7fcg";
    //不含七日信息
    //strUrl ="http://gfeljm.tianqiapi.com/api?unescape=1&version=v61&appid=25274265&appsecret=8ZTW7fcg";
    QNetworkRequest res(strUrl);
    //指定url地址
    replay = manager->get(res);
    manager->get(res);
    // 网络数据请求
    connect(manager ,&QNetworkAccessManager::finished,this,&Widget::readHttpReply);

    mWeekList <<  ui->labelDay1 << ui->labelDay2 << ui->labelDay3
              <<  ui->labelDay4 << ui->labelDay5 << ui->labelDay6;
    mDataList <<  ui->labelData1 << ui->labelData2 << ui->labelData3
              <<  ui->labelData4 << ui->labelData5 << ui->labelData6;
    mIconList << ui->labelDay1Weather << ui->labelDay2Weather << ui->labelDay3Weather
                 << ui->labelDay4Weather << ui->labelDay5Weather << ui->labelDay6Weather ;
    mWeaDataList << ui->labelData1Weather << ui->labelData2Weather << ui->labelData3Weather
                 << ui->labelData4Weather << ui->labelData5Weather << ui->labelData6Weather;
    mAirqList   << ui->labelAir1 << ui->labelAir2 << ui->labelAir3
                << ui->labelAir4 << ui->labelAir5 << ui->labelAir6;
    mFxList     << ui->labelDay1Wind << ui->labelDay2Wind << ui->labelDay3Wind
                << ui->labelDay4Wind << ui->labelDay5Wind << ui->labelDay6Wind;
    mFlList     << ui->labelData1Wind << ui->labelData2Wind << ui->labelData3Wind
                << ui->labelData3Wind << ui->labelData4Wind << ui->labelData6Wind;
    //设置图标
    iconMap.insert("特大扬沙", ":/icon_weather/teidayangsha.png");
    iconMap.insert("扬沙", ":/icon_weather/yangsha.png");
    iconMap.insert("暴雪", ":/icon_weather/baoxue.png");
    iconMap.insert("多云转晴", ":/icon_weather/duoyunzhuanqing.png");
    iconMap.insert("暴雨转晴", ":/icon_weather/baoyuzhuanqing.png");
    iconMap.insert("小雨转晴", ":/icon_weather/dayuzhuanqing.png");
    iconMap.insert("小雨转多云", ":/icon_weather/dayuzhuanqing.png");
    iconMap.insert("雨夹雪", ":/icon_weather/yujiaxue.png");
    iconMap.insert("少云", ":/icon_weather/shaoyun.png");
    iconMap.insert("闪电", ":/icon_weather/shandian.png");
    iconMap.insert("晚间晴天", ":/icon_weather/wanjianqingtian.png");
    iconMap.insert("晚间多云转晴", ":/icon_weather/wanjianduoyunzhuanqing.png");
    iconMap.insert("晚间多云", ":/icon_weather/wanjianduoyun.png");
    iconMap.insert("晚间少云", ":/icon_weather/wanjianshaoyun.png");
    iconMap.insert("晴天", ":/icon_weather/qingtian.png");
    iconMap.insert("晴", ":/icon_weather/qingtian.png");
    iconMap.insert("多云", ":/icon_weather/duoyun.png");
    iconMap.insert("阴天", ":/icon_weather/yintian.png");
    iconMap.insert("阴", ":/icon_weather/yintian.png");
    iconMap.insert("小雨", ":/icon_weather/xiaoyu.png");
    iconMap.insert("中雨", ":/icon_weather/xiaoyu.png");
    iconMap.insert("雨", ":/icon_weather/xiaoyu.png");
    iconMap.insert("大雨", ":/icon_weather/dayu.png");
    iconMap.insert("暴雨", ":/icon_weather/baoyu.png");
    iconMap.insert("大暴雨", ":/icon_weather/baoyu.png");
    iconMap.insert("大到暴雨", ":/icon_weather/baoyu.png");
    iconMap.insert("雷阵雨", ":/icon_weather/leizhenyu.png");
    iconMap.insert("特大雷阵雨", ":/icon_weather/tedaleizhenyu.png");
    iconMap.insert("小雪", ":/icon_weather/xiaoxue.png");
    iconMap.insert("中雪", ":/icon_weather/zhongxue.png");
    iconMap.insert("大雪", ":/icon_weather/daxue.png");
    iconMap.insert("雾", ":/icon_weather/wu.png");
    iconMap.insert("霾", ":/icon_weather/mai.png");
    iconMap.insert("沙尘", ":/icon_weather/shachen.png");

    ui->widget0404->installEventFilter(this);
    ui->widget0405->installEventFilter(this);


}
/* QMenu menu;
 QAction *at = actions[0]; // Assumes actions is not empty
 foreach (QAction *a, actions)
     menu.addAction(a);
 menu.exec(pos, at);*/

Widget::~Widget()
{
    delete ui;
}
/*
QNetworkAccessManager *manager = new QNetworkAccessManager(this);
 connect(manager, &QNetworkAccessManager::finished,
         this, &MyClass::replyFinished);

 manager->get(QNetworkRequest(QUrl("http://qt-project.org")));*/

void Widget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::RightButton)
    {
        //qDebug() << "right clicked";
        menuQuit->exec(QCursor::pos());
    }
    //鼠标当前位置 event->globalPos()
    //窗口位置 this->pos()
    //窗口新位置 event->globalPos() - mofset
    if(event->button() == Qt::LeftButton)
    {
        // qDebug() << event->globalPos() << this->pos();
        mofset = event->pos();
    }
}
//鼠标左键按下后的移动，设置窗口位置
void Widget::mouseMoveEvent(QMouseEvent *event)
{
    this->move(event->globalPos() - mofset);
}

bool Widget::eventFilter(QObject *watched, QEvent *event)
{
      if(watched == ui->widget0404 && event->type() == QEvent::Paint){
              drawTemHign();
              return true;
      }
      if(watched == ui->widget0405 && event->type() == QEvent::Paint){
              drawTemLow();
              return true;
      }
      return  QWidget::eventFilter(watched, event);
}



void Widget::parseWeatherJsonData(QByteArray rawData)
{
    QJsonDocument jsonObj = QJsonDocument::fromJson(rawData);
    if(!jsonObj.isNull() && jsonObj.isObject()){
        QJsonObject objRoot = jsonObj.object();
        //解析日期
        QString date = objRoot["date"].toString();
        QString week = objRoot["week"].toString();
        ui->labelCurrentData->setText(date+"  "+week);
        //解析城市
        QString city = objRoot["city"].toString();
        ui->labelCity->setText(city+"市");
        //解析当前温度
        QString tem = objRoot["tem"].toString();
        ui->labelTmp->setText(tem+"℃");
        //解析当前温度范围
        QString temlow = objRoot["tem2"].toString();
        QString temmax = objRoot["tem1"].toString();
        ui->labelTmpRange->setText(temlow+"~"+temmax+"℃");
        //解析当前天气
        QString weatherType = objRoot["wea"].toString();
        ui->labelweatherType->setText(weatherType);
        ui->labelweatherIcon->setPixmap(iconMap[weatherType]);
        //感冒指数
        ui->labelganmao->setText(objRoot["air_tips"].toString());
        //风向
        ui->labelFXt1->setText(objRoot["win"].toString());
        //风向等级
        ui->labelFXt2->setText(objRoot["win_speed"].toString());
        //PM2.5
        ui->labelPM25Data->setText(objRoot["air"].toString());
        //湿度
        ui->labelWetData->setText(objRoot["humidity"].toString());
        //空气质量
        ui->labelAirData->setText(objRoot["air_level"].toString());




    }
}

void Widget::parseWeatherJsonDataNew(QByteArray rawData)
{
    QJsonDocument jsonObj = QJsonDocument::fromJson(rawData);
    if(!jsonObj.isNull() && jsonObj.isObject()){
        QJsonObject objRoot = jsonObj.object();
        days[0].mcity = objRoot["city"].toString();
        days[0].mpm25 = objRoot["aqi"].toObject()["pm25"].toString();
        if(objRoot.contains("data") && objRoot["data"].isArray()){
            QJsonArray weaArray = objRoot["data"].toArray();
            for(int i=0;i < weaArray.size(); ++i)
            {
                QJsonObject obj = weaArray[i].toObject();
                days[i].mdate = obj["date"].toString();
                days[i].mweek = obj["week"].toString();
                days[i].mweatype = obj["wea"].toString();
                days[i].mtemp = obj["tem"].toString();
                days[i].mtmphign = obj["tem1"].toString();
                days[i].mtmplow = obj["tem2"].toString();
                days[i].mfx = obj["win"].toArray()[0].toString();
                days[i].mfl = obj["win_speed"].toString();
                days[i].mair = obj["air_level"].toString();
                days[i].mwet= obj["humidity"].toString();
                days[i].mtips= obj["index"].toArray()[3].toObject()["desc"].toString();
            }
        }
    }
    updateUI();

}

void Widget::updateUI()
{
    //解析日期
    ui->labelCurrentData->setText(days[0].mdate+"  "+days[0].mweek);
    //解析城市
    ui->labelCity->setText(days[0].mcity+"市");
    //解析当前温度
    ui->labelTmp->setText(days[0].mtemp+"℃");
    //解析当前温度范围
    ui->labelTmpRange->setText(days[0].mtmplow+"℃"+"~"+days[0].mtmphign+"℃");
    //解析当前天气
    ui->labelweatherType->setText(days[0].mweatype);
    ui->labelweatherIcon->setPixmap(iconMap[days[0].mweatype]);
    //感冒指数
    ui->labelganmao->setText(days[0].mtips);
    //风向
    ui->labelFXt1->setText(days[0].mfx);
    //风向等级
    ui->labelFXt2->setText(days[0].mfl);
    //PM2.5
    ui->labelPM25Data->setText(days[0].mpm25);
    //湿度
    ui->labelWetData->setText(days[0].mwet);
    //空气质量
    ui->labelAirData->setText(days[0].mair);

    for(int i=0;i < 6;i++){
        QStringList dayList = days[i].mdate.split("-");
        mDataList[i]->setText(dayList.at(1)+"-"+dayList.at(2)); //2025-8-1

        if(i > 2)
        mWeekList[i]->setText(days[i].mweek);
        int index = days[i].mweatype.indexOf("转");
        if(index !=-1){
           mIconList[i]->setPixmap(iconMap[days[i].mweatype.left(index)]);
        }else{
           mIconList[i]->setPixmap(iconMap[days[i].mweatype]);
        }
        mWeaDataList[i]->setText(days[i].mweatype);
        mAirqList[i]->setText(days[i].mair);
        QString airq = days[i].mair;
        if(airq == "优")
        {
            mAirqList[i]->setStyleSheet("background-color: rgb(85, 170, 0); border-radius: 8px;");
        }
        if(airq == "良")
        {
            mAirqList[i]->setStyleSheet("background-color: rgb(255, 121, 43); border-radius: 8px;");
        }
        if(airq == "轻度")
        {
            mAirqList[i]->setStyleSheet("background-color: rgb(255, 198, 26); border-radius: 8px");
        }
        if(airq == "中度")
        {
            mAirqList[i]->setStyleSheet("background-color: rgb(255, 238, 44); border-radius: 8px");
        }
        if(airq == "重度")
        {
            mAirqList[i]->setStyleSheet("background-color: rgb(255, 85, 0); border-radius: 8px");
        }



        mFxList[i]->setText(days[i].mfx);
        mFlList[i]->setText(days[i].mfl);
    }
    update();

}

void Widget::drawTemHign()
{
    QPainter painter(ui->widget0404);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::yellow);
    painter.setBrush(Qt::yellow);

    //定义出6个点
    int ave;
    int sum=0;
    int offSet = 0;
    int middle = ui->widget0404->height()/2;
    for(int i=0;i<6;i++)
     sum+= days[i].mtmphign.toInt();
    ave = sum / 6;
    QPoint points[6];
    for(int i=0;i < 6;i++ ){
        points[i].setX(mAirqList[i]->x() + mAirqList[i]->width()/2);
        offSet = (days[i].mtmphign.toInt() - ave)*3;
        points[i].setY(middle - offSet);
        //画出6个点
        painter.drawEllipse(QPoint(points[i]),3,3);
        //画出当前温度
        painter.drawText(points[i].x()-10,points[i].y()-10, days[i].mtmphign+"°");
    }
     for(int i=0;i < 5;i++ ){
         painter.drawLine(points[i],points[i+1]);
      }
}

void Widget::drawTemLow()
{
    QPainter painter(ui->widget0405);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::blue);
    painter.setBrush(Qt::blue);

    //定义出6个点
    int ave;
    int sum=0;
    int offSet = 0;
    int middle = ui->widget0404->height()/2;
    for(int i=0;i<6;i++)
     sum+= days[i].mtmplow.toInt();
    ave = sum / 6;
    QPoint points[6];
    for(int i=0;i < 6;i++ ){
        points[i].setX(mAirqList[i]->x() + mAirqList[i]->width()/2);
        offSet = (days[i].mtmplow.toInt() - ave)*3;
        points[i].setY(middle - offSet);
        //画出6个点
        painter.drawEllipse(QPoint(points[i]),3,3);
        //画出当前温度
        painter.drawText(points[i].x()-10,points[i].y()-10, days[i].mtmplow+"°");
    }
     for(int i=0;i < 5;i++ ){
         painter.drawLine(points[i],points[i+1]);
      }
}

void Widget::readHttpReply(QNetworkReply *reply)
{
    int resCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    //qDebug() <<resCode;
    if(reply->error() == QNetworkReply::NoError && resCode == 200){
        //大多数网址字符UTF-8
        QByteArray data = reply -> readAll();
        //parseWeatherJsonData(data);
        parseWeatherJsonDataNew(data);
        // qDebug() << QString::fromUtf8(data);
    }else{
        // qDebug() << "请求失败：" << replay->errorString();
        // QMessageBox::StandardButton
        // warning(QWidget *parent, const QString &title, const QString &text, QMessageBox::StandardButtons buttons = Ok, QMessageBox::StandardButton defaultButton = NoButton)
        // QMessageBox::warning(this,"错误","网络请求失败",QMessageBox::Ok);
        QMessageBox mes;
        mes.setWindowTitle("错误");
        mes.setText("网络请求失败");
        mes.setStyleSheet("QPushButton {color:red}");
        mes.setStandardButtons(QMessageBox::Ok);
        mes.exec();


    }
}

void Widget::on_btnSearch_clicked()
{
    QString cityNameFromUser = ui->lineEditCiy->text();
    QString cityCode = cityCodeUtl.getCityCode(cityNameFromUser);
    if(cityCode != NULL){
        strUrl += "&cityid=" + cityCode;
        manager->get(QNetworkRequest(QUrl(strUrl)));
    }else{
        QMessageBox mes;
        mes.setWindowTitle("错误");
        mes.setText("请输入正确城市名称");
        mes.setStyleSheet("QPushButton {color:red}");
        mes.setStandardButtons(QMessageBox::Ok);
        mes.exec();
    }
}

void Widget::on_lineEditCiy_returnPressed()
{
    on_btnSearch_clicked();
}
