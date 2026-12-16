/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include <QtTest/QtTest>
#include <QDataStream>
#include <QTimeZone>
#include "../include/wsjtxListener.h"

// The WSJT-X listener accepts UDP from any host, so every length field in a
// datagram is attacker-controlled. These tests feed crafted datagrams to the
// parser: a string length larger than the datagram must be rejected without
// allocating it (a ~20-byte packet claiming 4 GiB used to crash CLX).
class TestWsjtxListener : public QObject
{
    Q_OBJECT

private slots:
    void testValidQsoLoggedParses();
    void testHugeLengthInHeaderRejected();
    void testLengthBeyondDatagramRejected();
    void testHugeLengthInQsoLoggedRejected();
    void testNullAndEmptyStrings();
};

namespace {

constexpr quint32 kMagic = 0xADBCCBDA;
constexpr quint32 kSchema = 2;
constexpr quint32 kQsoLogged = 5;

// WSJT-X strings are QByteArray-encoded: quint32 length + raw UTF-8.
void putUtf8(QDataStream& s, const QString& text)
{
    const QByteArray b = text.toUtf8();
    s << quint32(b.size());
    s.writeRawData(b.constData(), int(b.size()));
}

void putDateTime(QDataStream& s, const QDateTime& dt)
{
    s << qint64(dt.date().toJulianDay())
      << quint32(dt.time().msecsSinceStartOfDay())
      << quint8(1);   // Qt::UTC
}

QByteArray header(quint32 type, const QString& clientId = QStringLiteral("WSJT-X"))
{
    QByteArray out;
    QDataStream s(&out, QIODevice::WriteOnly);
    s.setByteOrder(QDataStream::BigEndian);
    s << kMagic << kSchema << type;
    putUtf8(s, clientId);
    return out;
}

QDataStream* reader(const QByteArray& data)
{
    auto* s = new QDataStream(data);
    s->setByteOrder(QDataStream::BigEndian);
    return s;
}

} // namespace

void TestWsjtxListener::testValidQsoLoggedParses()
{
    const QDateTime t(QDate(2026, 11, 7), QTime(21, 15, 0), QTimeZone::utc());
    QByteArray data = header(kQsoLogged);
    {
        QDataStream s(&data, QIODevice::WriteOnly | QIODevice::Append);
        s.setByteOrder(QDataStream::BigEndian);
        putDateTime(s, t);                         // timeOff
        putUtf8(s, QStringLiteral("K1ABC"));       // dxCall
        putUtf8(s, QStringLiteral("FN42"));        // dxGrid
        s << quint64(14074000);                    // txFreq
        putUtf8(s, QStringLiteral("FT8"));         // mode
        putUtf8(s, QStringLiteral("-10"));         // reportSent
        putUtf8(s, QStringLiteral("-12"));         // reportReceived
        putUtf8(s, QStringLiteral("100"));         // txPower
        putUtf8(s, QString());                     // comments
        putUtf8(s, QStringLiteral("Bob"));         // name
        putDateTime(s, t);                         // timeOn
        putUtf8(s, QString());                     // operatorCall
        putUtf8(s, QStringLiteral("N9OH"));        // deCall
        putUtf8(s, QStringLiteral("EL96"));        // deGrid
        putUtf8(s, QStringLiteral("EL96"));        // exchangeSent
        putUtf8(s, QStringLiteral("FN42"));        // exchangeReceived
    }

    QScopedPointer<QDataStream> s(reader(data));
    quint32 type = 0;
    QString clientId;
    QVERIFY(WsjtxListener::parseHeader(*s, type, clientId));
    QCOMPARE(type, kQsoLogged);
    QCOMPARE(clientId, QStringLiteral("WSJT-X"));

    WsjtxQsoData qso;
    QVERIFY(WsjtxListener::parseQsoLogged(*s, qso));
    QCOMPARE(qso.callsign, QStringLiteral("K1ABC"));
    QCOMPARE(qso.gridSquare, QStringLiteral("FN42"));
    QCOMPARE(qso.frequencyHz, quint64(14074000));
    QCOMPARE(qso.mode, QStringLiteral("FT8"));
    QCOMPARE(qso.reportReceived, QStringLiteral("-12"));
    QCOMPARE(qso.operatorName, QStringLiteral("Bob"));
    QCOMPARE(qso.exchangeReceived, QStringLiteral("FN42"));
    QCOMPARE(qso.timeOn, t);
}

// The reported attack: magic + schema + type, then a clientId length of
// 0xFFFFFFFE and nothing else. Must fail fast without a 4 GiB allocation.
void TestWsjtxListener::testHugeLengthInHeaderRejected()
{
    QByteArray data;
    {
        QDataStream s(&data, QIODevice::WriteOnly);
        s.setByteOrder(QDataStream::BigEndian);
        s << kMagic << kSchema << kQsoLogged << quint32(0xFFFFFFFE);
    }
    QScopedPointer<QDataStream> s(reader(data));
    quint32 type = 0;
    QString clientId;
    QVERIFY(!WsjtxListener::parseHeader(*s, type, clientId));
    QVERIFY(clientId.isEmpty());
}

void TestWsjtxListener::testLengthBeyondDatagramRejected()
{
    QByteArray data;
    {
        QDataStream s(&data, QIODevice::WriteOnly);
        s.setByteOrder(QDataStream::BigEndian);
        s << quint32(100);              // claims 100 bytes...
        s.writeRawData("K1ABC", 5);     // ...delivers 5
    }
    QScopedPointer<QDataStream> s(reader(data));
    QVERIFY(WsjtxListener::readUtf8(*s).isEmpty());
    QCOMPARE(s->status(), QDataStream::ReadCorruptData);
    // Once corrupt, later reads stay empty rather than parsing garbage.
    QVERIFY(WsjtxListener::readUtf8(*s).isEmpty());
}

void TestWsjtxListener::testHugeLengthInQsoLoggedRejected()
{
    QByteArray data = header(kQsoLogged);
    {
        QDataStream s(&data, QIODevice::WriteOnly | QIODevice::Append);
        s.setByteOrder(QDataStream::BigEndian);
        putDateTime(s, QDateTime(QDate(2026, 11, 7), QTime(21, 15), QTimeZone::utc()));
        s << quint32(0x7FFFFFFF);       // dxCall length: 2 GiB
        s.writeRawData("K1ABC", 5);
    }
    QScopedPointer<QDataStream> s(reader(data));
    quint32 type = 0;
    QString clientId;
    QVERIFY(WsjtxListener::parseHeader(*s, type, clientId));
    WsjtxQsoData qso;
    QVERIFY(!WsjtxListener::parseQsoLogged(*s, qso));
    QVERIFY(qso.callsign.isEmpty());
}

void TestWsjtxListener::testNullAndEmptyStrings()
{
    QByteArray data;
    {
        QDataStream s(&data, QIODevice::WriteOnly);
        s.setByteOrder(QDataStream::BigEndian);
        s << quint32(0xFFFFFFFF);       // null QByteArray
        s << quint32(0);                // empty
        putUtf8(s, QStringLiteral("OK"));
    }
    QScopedPointer<QDataStream> s(reader(data));
    QVERIFY(WsjtxListener::readUtf8(*s).isEmpty());
    QVERIFY(WsjtxListener::readUtf8(*s).isEmpty());
    QCOMPARE(WsjtxListener::readUtf8(*s), QStringLiteral("OK"));
    QCOMPARE(s->status(), QDataStream::Ok);
}

QTEST_MAIN(TestWsjtxListener)
#include "test_wsjtxlistener.moc"
