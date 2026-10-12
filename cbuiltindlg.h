#ifndef CBUILTINDLG_H
#define CBUILTINDLG_H

#include <QDialog>
#include <QtWidgets>

class CBuiltInDlg : public QDialog
{
    Q_OBJECT

private:
    QTextEdit*   displayTextEdit;
    QPushButton* colorPushBtn;
    QPushButton* errorPushBtn;
    QPushButton* filePushBtn;
    QPushButton* fontPushBtn;
    QPushButton* inputPushBtn;
    QPushButton* pagePushBtn;
    QPushButton* progressPushBtn;
    QPushButton* printPushBtn;
    QPushButton* textcolorPushBtn;

private slots:
    void doPushBtn();

public:
    explicit CBuiltInDlg(QWidget *parent = nullptr);
    ~CBuiltInDlg() override;
};



#endif // CBUILTINDLG_H
