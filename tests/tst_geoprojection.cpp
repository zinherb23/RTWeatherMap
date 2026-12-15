#include "core/GeoProjection.h"

#include <QTest>
#include <cmath>

class TestGeoProjection : public QObject
{
    Q_OBJECT

private slots:
    void placesOurStations();
    void northIsUpEastIsRight();
    void toLatLonIsTheReverse();
};

namespace {
// true if a and b differ by less than tolerance
bool near(double a, double b, double tolerance)
{
    return std::abs(a - b) < tolerance;
}
} // namespace

void TestGeoProjection::placesOurStations()
{
    // The expected pixels were measured on taiwan.png: each one is on land.
    const QPointF yangmingshan = GeoProjection::toPixel(25.162078, 121.544547);
    QVERIFY(near(yangmingshan.x(), 756.7, 1.0));
    QVERIFY(near(yangmingshan.y(), 288.9, 1.0));

    const QPointF kaohsiung = GeoProjection::toPixel(22.730432, 120.312516);
    QVERIFY(near(kaohsiung.x(), 531.3, 1.0));
    QVERIFY(near(kaohsiung.y(), 780.7, 1.0));
}

void TestGeoProjection::northIsUpEastIsRight()
{
    const QPointF north = GeoProjection::toPixel(25.0, 121.0);
    const QPointF south = GeoProjection::toPixel(23.0, 121.0);
    QVERIFY(north.y() < south.y());   // different direction

    const QPointF west = GeoProjection::toPixel(24.0, 120.5);
    const QPointF east = GeoProjection::toPixel(24.0, 121.5);
    QVERIFY(west.x() < east.x());
}

void TestGeoProjection::toLatLonIsTheReverse()
{
    // accuracy of transformation
    const QPointF pixel = GeoProjection::toPixel(24.145736, 120.684075);
    const QPointF back = GeoProjection::toLatLon(pixel);
    QVERIFY(near(back.x(), 24.145736, 1e-9));    // latitude
    QVERIFY(near(back.y(), 120.684075, 1e-9));   // longitude
}

QTEST_APPLESS_MAIN(TestGeoProjection)
#include "tst_geoprojection.moc"
