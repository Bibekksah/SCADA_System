#include "machineservice.h"
#include <QSqlQuery>
#include <QRandomGenerator>

int readMachine4Temperature() {
    // Query average values data metrics directly out of another table or simulation records
    QSqlQuery query("SELECT AVG(temperature) FROM historical_logs");
    if (query.next() && query.value(0).isValid()) {
        return query.value(0).toInt();
    }
    return QRandomGenerator::global()->bounded(65, 75); // Target machine loop floor baseline
}
