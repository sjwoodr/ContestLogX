/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include "contestDefUtils.h"

#include <QHash>
#include <QJsonArray>

namespace {

// Mirrors MainWindow::isFieldVisible: a qsoFields column with a visibleWhen
// is shown only when the named prompt's answer is in its values list.
bool columnVisible(const QJsonObject& contestDef, const QString& column,
                   const ContestDefUtils::PromptLookup& promptValue)
{
    for (const QJsonValue& v : contestDef["qsoFields"].toArray()) {
        const QJsonObject field = v.toObject();
        if (field["column"].toString() != column || !field.contains("visibleWhen"))
            continue;
        const QJsonObject vw = field["visibleWhen"].toObject();
        const QString actual = promptValue ? promptValue(vw["promptId"].toString()) : QString();
        for (const QJsonValue& allowed : vw["values"].toArray()) {
            if (allowed.toString() == actual)
                return true;
        }
        return false;
    }
    return true;
}

} // namespace

bool ContestDefUtils::sendsSerialNumber(const QJsonObject& contestDef,
                                        const QString& stationClass,
                                        const PromptLookup& promptValue)
{
    if (!stationClass.isEmpty()) {
        for (const QJsonValue& v : contestDef["stationClasses"].toObject()["classes"].toArray()) {
            const QJsonObject cls = v.toObject();
            if (cls["id"].toString() == stationClass
                    && cls["exchangeSent"].toObject()["type"].toString() == "serial")
                return true;
        }
    }

    for (const QJsonValue& v : contestDef["exchangeFields"].toObject()["sent"].toArray()) {
        const QJsonObject field = v.toObject();
        if (field["type"].toString() == "serial")
            return columnVisible(contestDef, field["name"].toString(), promptValue);
    }
    return false;
}

QString ContestDefUtils::entryFieldLabel(const QJsonObject& contestDef, const QString& column)
{
    const QJsonArray qsoFields = contestDef.value(QStringLiteral("qsoFields")).toArray();
    for (const QJsonValue& v : qsoFields) {
        const QJsonObject field = v.toObject();
        if (field.value(QStringLiteral("column")).toString() != column)
            continue;
        QString name = field.value(QStringLiteral("name")).toString().trimmed();
        if (name.isEmpty())
            break;
        for (const QString& suffix : {QStringLiteral(" Received"), QStringLiteral(" Rcvd")}) {
            if (name.size() > suffix.size() && name.endsWith(suffix, Qt::CaseInsensitive)) {
                name.chop(suffix.size());
                break;
            }
        }
        return name;
    }

    // No friendly name: drop the lowercase received suffix ("RSTr" -> "RST"),
    // and say "Sent" for a sent field so a panel with both RSTs and RSTr
    // (General DXCC) doesn't show two "RST" boxes. Spell out the codes that
    // read as words so they match the contests that do name them.
    if (column.size() > 1 && (column.endsWith(QLatin1Char('r')) || column.endsWith(QLatin1Char('s')))
        && column.at(column.size() - 2).isUpper()) {
        static const QHash<QString, QString> kWords = {
            {QStringLiteral("EXCH"), QStringLiteral("Exch")},
            {QStringLiteral("NAME"), QStringLiteral("Name")},
        };
        const QString base = column.left(column.size() - 1);
        const QString label = kWords.value(base, base);
        return column.endsWith(QLatin1Char('s')) ? label + QStringLiteral(" Sent") : label;
    }
    return column;
}
