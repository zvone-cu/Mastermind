#include "playertabledialog.h"
#include "path_helper.h"
#include "ui_playertabledialog.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>

PlayerTableDialog::PlayerTableDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PlayerTableDialog)
{
    ui->setupUi(this);
    model = new QStandardItemModel(this);
    ui->playerTableView->setModel(model);
    ui->playerTableView->setStyleSheet("QTableView { color: white; selection-background-color: #8B4513; }" // Set text color to white and selection color
                                     "QHeaderView::section { background-color: #5C3317; color: white; }" // Set header background and text color
                                     );

    loadPlayerResults();
}

PlayerTableDialog::~PlayerTableDialog()
{
    delete ui;
}

void PlayerTableDialog::loadPlayerResults()
{
    const QString TOTAL_RESULTS_CSV_PATH = getPlayersTotalResultsFilePath();

    QFile file(TOTAL_RESULTS_CSV_PATH);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "<span style='color: white;'>Could not open player results file: " + file.errorString()+"</span>");

        qDebug() << "Could not open file:" << TOTAL_RESULTS_CSV_PATH << file.errorString();
        return;
    }

    QTextStream in(&file);
    QString headerLine = in.readLine(); // Read header line
    QStringList headers = headerLine.split(',');

    // Set headers for the table, including the calculated field
    model->setColumnCount(4);
    model->setHeaderData(0, Qt::Horizontal, headers[0]); // Player Name
    model->setHeaderData(1, Qt::Horizontal, headers[1]); // Solved
    model->setHeaderData(2, Qt::Horizontal, headers[2]); // Failed
    model->setHeaderData(3, Qt::Horizontal, "Solved Percentage");

    int row = 0;
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList fields = line.split(',');

        if (fields.size() >= 3) {
            model->setRowCount(row + 1);
            model->setItem(row, 0, new QStandardItem(fields[0]));
            model->setItem(row, 1, new QStandardItem(fields[1]));
            model->setItem(row, 2, new QStandardItem(fields[2]));

            int solved = fields[1].toInt();
            int failed = fields[2].toInt();
            double total = solved + failed;
            double percentage = (total > 0) ? (static_cast<double>(solved) / total) * 100.0 : 0.0;
            model->setItem(row, 3, new QStandardItem(QString::number(percentage, 'f', 2) + "%"));
            row++;
        }
    }

    file.close();
    ui->playerTableView->resizeColumnsToContents();
}
