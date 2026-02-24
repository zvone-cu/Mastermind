#include "configurationdialog.h"
#include "ui_configurationdialog.h"
#include <cmath>

ConfigurationDialog::ConfigurationDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ConfigurationDialog)
{
    ui->setupUi(this);

    // Set stylesheet for white text
    this->setStyleSheet("QLabel { color: white; }"
                        "QLineEdit { color: white; }"
                        "QDialogButtonBox QPushButton { color: white; }");

    // Fix for Qt6 QOverload issue in .ui connections and display real entropy in bits
    auto updateEntropyLabel = [this](int value) {
        double realEntropy = std::log2(static_cast<double>(value));
        ui->entropyValueLabel->setText(QString("%1 (%2 bits)").arg(value).arg(realEntropy, 0, 'f', 2));
    };

    //QObject::connect(ui->entropySlider, &QSlider::valueChanged, ui->entropyValueLabel, QOverload<int>::of(&QLabel::setNum));
    QObject::connect(ui->entropySlider, &QSlider::valueChanged, this, updateEntropyLabel);


    // Initialize label with the current slider value
    updateEntropyLabel(ui->entropySlider->value());
}

ConfigurationDialog::~ConfigurationDialog()
{
    delete ui;
}

int ConfigurationDialog::entropy() const
{
    return ui->entropySlider->value();
}

void ConfigurationDialog::setEntropy(int entropy)
{
    ui->entropySlider->setValue(entropy);
}

QString ConfigurationDialog::playerName() const
{
    return ui->playerNameLineEdit->text();
}

void ConfigurationDialog::setPlayerName(const QString &name)
{
    ui->playerNameLineEdit->setText(name);
}
