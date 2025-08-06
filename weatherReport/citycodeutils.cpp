#include "citycodeutils.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QJsonArray>
#include <QFile>
#include <QJsonObject>
cityCodeUtils::cityCodeUtils()
{

}

QString cityCodeUtils::getCityCode(QString name)
{
    if(cityMap.isEmpty()){
      initCityMap();
    }
     QMap<QString, QString>::iterator i = cityMap.find(name);
     if(i == cityMap.end()){
         i = cityMap.find(name + "市");
         if(i == cityMap.end()){
              i = cityMap.find(name + "县");
         }
         if(i == cityMap.end()){
              i = cityMap.find(name + "区");
         }
         if(i == cityMap.end())
             return  "";
     }
     return i.value();

}

void cityCodeUtils::initCityMap()
{
    QFile file(":/citycode.json");
    file.open(QIODevice::ReadOnly);
    QByteArray rawData =   file.readAll();
    file.close();

    QJsonDocument jsonDoc = QJsonDocument::fromJson(rawData);
    if(jsonDoc.isArray())
    {
        QJsonArray citys = jsonDoc.array();
        for(QJsonValue val : citys){
            if(val.isObject()){
                QString cityName = val["city_name"].toString();
                QString cityCode = val["city_code"].toString();
                cityMap.insert(cityName,cityCode);
            }
        }
    }
}
