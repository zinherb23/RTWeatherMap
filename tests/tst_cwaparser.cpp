#include "core/CwaParser.h"

#include <QTest>

// tests for CwaParser
class TestCwaParser : public QObject
{
    Q_OBJECT

private slots:
    void readsAStation();
    void picksWgs84Coordinates();
    void missingValuesBecomeNoReading();
    void realValuesAreKept();
    void keepsOurStationOrder();
    void rejectsBadJson();
    void rejectsApiError();
};

namespace {

// test data with one has rain "-990.0" and the other has temperature "-99".
const char *kJson = R"JSON({
 "success": "true",
 "records": { "Station": [
  { "StationName": "臺中", "StationId": "467490",
    "ObsTime": { "DateTime": "2026-09-07T21:20:00+08:00" },
    "GeoInfo": {
      "CountyName": "臺中市",
      "Coordinates": [
        { "CoordinateName": "TWD67", "StationLatitude": "24.147536", "StationLongitude": "120.675875" },
        { "CoordinateName": "WGS84", "StationLatitude": "24.145736", "StationLongitude": "120.684075" } ] },
    "WeatherElement": { "AirTemperature": "26.0", "RelativeHumidity": "75",
                        "WindSpeed": "1.1", "Now": { "Precipitation": "0.0" } } },
  { "StationName": "陽明山", "StationId": "466930",
    "ObsTime": { "DateTime": "2026-09-07T21:20:00+08:00" },
    "GeoInfo": {
      "CountyName": "臺北市",
      "Coordinates": [
        { "CoordinateName": "WGS84", "StationLatitude": "25.162078", "StationLongitude": "121.544547" } ] },
    "WeatherElement": { "AirTemperature": "18.9", "RelativeHumidity": "89",
                        "WindSpeed": "2.4", "Now": { "Precipitation": "-990.0" } } },
  { "StationName": "高雄", "StationId": "467441",
    "ObsTime": { "DateTime": "2026-09-07T21:20:00+08:00" },
    "GeoInfo": {
      "CountyName": "高雄市",
      "Coordinates": [
        { "CoordinateName": "WGS84", "StationLatitude": "22.730432", "StationLongitude": "120.312516" } ] },
    "WeatherElement": { "AirTemperature": "-99", "RelativeHumidity": "70",
                        "WindSpeed": "2.8", "Now": { "Precipitation": "0.0" } } }
 ] } })JSON";

const QStringList kAll = { "臺中", "陽明山", "高雄" };

} // namespace

void TestCwaParser::readsAStation()
{
    const CwaParser::Result r = CwaParser::parse(kJson, kAll);

    QVERIFY(r.ok);
    QCOMPARE(r.observations.size(), 3);

    const Observation &taichung = r.observations[0];
    QCOMPARE(taichung.stationName, QString("臺中"));
    QCOMPARE(taichung.county, QString("臺中市"));
    QCOMPARE(*taichung.temperature.value, 26.0);
    QCOMPARE(*taichung.humidity.value, 75.0);
    QCOMPARE(*taichung.rain.value, 0.0);
    QVERIFY(taichung.obsTime.isValid());
}

void TestCwaParser::picksWgs84Coordinates()
{
    // two coordinate systems: use WGS84
    const CwaParser::Result r = CwaParser::parse(kJson, kAll);
    QCOMPARE(r.observations[0].latitude, 24.145736);
    QCOMPARE(r.observations[0].longitude, 120.684075);
}

void TestCwaParser::missingValuesBecomeNoReading()
{
    QVERIFY(!CwaParser::toReading("-99").isValid());
    QVERIFY(!CwaParser::toReading("-99.0").isValid());
    QVERIFY(!CwaParser::toReading("-990").isValid());
    QVERIFY(!CwaParser::toReading("-990.0").isValid());
    QVERIFY(!CwaParser::toReading("").isValid());
    QVERIFY(!CwaParser::toReading("N/A").isValid());

    const CwaParser::Result r = CwaParser::parse(kJson, kAll);
    QVERIFY(!r.observations[1].rain.isValid());          // when rain is -990.0
    QVERIFY(!r.observations[2].temperature.isValid());   // when temperature is -99
}

void TestCwaParser::realValuesAreKept()
{
    QCOMPARE(*CwaParser::toReading("26.0").value, 26.0);
    QCOMPARE(*CwaParser::toReading("-2.5").value, -2.5);   // below zero
    QCOMPARE(*CwaParser::toReading("0.0").value, 0.0);     // zero
    QCOMPARE(*CwaParser::toReading("-98.9").value, -98.9); // close to -99
}

void TestCwaParser::keepsOurStationOrder()
{
    // a different order than the JSON, plus one station that does not exist.
    const CwaParser::Result r = CwaParser::parse(kJson, { "高雄", "陽明山", "不存在" });

    QVERIFY(r.ok);
    QCOMPARE(r.observations.size(), 2);
    QCOMPARE(r.observations[0].stationName, QString("高雄"));
    QCOMPARE(r.observations[1].stationName, QString("陽明山"));
}

void TestCwaParser::rejectsBadJson()
{
    const CwaParser::Result r = CwaParser::parse("{ this is not json", kAll);
    QVERIFY(!r.ok);
    QVERIFY(!r.errorString.isEmpty());
}


    // in CWA data when "success" is the STRING "false"
void TestCwaParser::rejectsApiError()
{

    const CwaParser::Result r = CwaParser::parse(R"({"success":"false"})", kAll);
    QVERIFY(!r.ok);
}

QTEST_APPLESS_MAIN(TestCwaParser)   // creates main()
#include "tst_cwaparser.moc"
