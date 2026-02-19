#include "configurationdialog.h"
#include "ui_configurationdialog.h"

ConfigurationDialog::ConfigurationDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ConfigurationDialog)
{
    ui->setupUi(this);

    // Set stylesheet for white text
    this->setStyleSheet("QLabel { color: white; }"
                        "QLineEdit { color: white; }"
                        "QDialogButtonBox QPushButton { color: white; }");

    // Fix for Qt6 QOverload issue in .ui connections
    QObject::connect(ui->entropySlider, &QSlider::valueChanged, ui->entropyValueLabel, QOverload<int>::of(&QLabel::setNum));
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
