#ifndef PLAYERTABLEDIALOG_H
#define PLAYERTABLEDIALOG_H

#include <QDialog>
#include <QStandardItemModel>

namespace Ui {
class PlayerTableDialog;
}

class PlayerTableDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PlayerTableDialog(QWidget *parent = nullptr);
    ~PlayerTableDialog();

private:
    Ui::PlayerTableDialog *ui;
    QStandardItemModel *model;

    void loadPlayerResults();
};

#endif // PLAYERTABLEDIALOG_H
