#include "cbuiltindlg.h"
#include <QtPrintSupport/qprinter.h>
#include <QtPrintSupport/qpagesetupdialog.h>
#include <QtPrintSupport/QPrintDialog>
#include <QtPrintSupport/QPrintPreviewDialog>
//#include <QDebug>

CBuiltInDlg::CBuiltInDlg(QWidget *parent) //建構函S數
    : QDialog(parent)
{
    QGridLayout* gridLayout = new QGridLayout;
    displayTextEdit = new QTextEdit("Qt內建對話盒示範");
    colorPushBtn    = new QPushButton("顏色對話盒");
    errorPushBtn    = new QPushButton("錯誤訊息對話盒");
    filePushBtn     = new QPushButton("檔案對話盒");
    fontPushBtn     = new QPushButton("字體對話盒");
    inputPushBtn    = new QPushButton("輸入對話盒");
    pagePushBtn     = new QPushButton("分頁設定對話盒");
    progressPushBtn = new QPushButton("進度對話盒");
    printPushBtn    = new QPushButton("列印對話盒");
    textcolorPushBtn = new QPushButton("顏色文字對話盒");

    gridLayout->addWidget(colorPushBtn,0,0,1,1);
    gridLayout->addWidget(errorPushBtn,0,1,1,1);
    gridLayout->addWidget(filePushBtn,0,2,1,1);
    gridLayout->addWidget(fontPushBtn,1,0,1,1);
    gridLayout->addWidget(inputPushBtn,1,1,1,1);
    gridLayout->addWidget(pagePushBtn,1,2,1,1);
    gridLayout->addWidget(progressPushBtn,2,0,1,1);
    gridLayout->addWidget(printPushBtn,2,1,1,1);
    gridLayout->addWidget(displayTextEdit,3,0,3,3);
    gridLayout->addWidget(textcolorPushBtn,2,2,1,1);

    setLayout(gridLayout);
    setWindowTitle("內間對話盒展示");
    resize(400,300);

    connect(colorPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(errorPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(filePushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(fontPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(inputPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(pagePushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(progressPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(printPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
    connect(textcolorPushBtn,SIGNAL(clicked()),this,SLOT(doPushBtn()));
}

CBuiltInDlg::~CBuiltInDlg() = default;

void CBuiltInDlg::doPushBtn() //槽函數實作
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (btn == colorPushBtn)
    {
        qDebug() << "來自顏色對話盒";
        QPalette palette = displayTextEdit->palette();
        const QColor& color = QColorDialog::getColor(palette.color(QPalette::Base),this,"選擇顏色");
        if(color.isValid())
        {
            palette.setColor(QPalette::Base, color);
            displayTextEdit->setPalette(palette);
        }
    }
    if (btn == errorPushBtn)
    {
        QErrorMessage box(this);
        box.setWindowTitle(QStringLiteral("錯誤訊息盒"));
        box.showMessage(QStringLiteral("錯誤訊息盒實例xx: "));
        box.showMessage(QStringLiteral("錯誤訊息盒實例yy: "));
        box.showMessage(QStringLiteral("錯誤訊息盒實例zz: "));
        box.exec();
    }
    if (btn == filePushBtn)
    {
        QString fileName = QFileDialog::getOpenFileName(this,"挑選檔案",".","任何檔案(*.*);;文字檔(*.txt);;HTML檔(*.html)");
        displayTextEdit->setText(fileName);
        //QString fileName = QFileDialog::getSaveFileName(this,"儲存檔案", ".");
        //displayTextEdit->setText(fileName);
    }
    if (btn == fontPushBtn)
    {
        bool ok;
        const QFont& font = QFontDialog::getFont(&ok,displayTextEdit->font(),this,QStringLiteral("字體對話盒"));
        if (ok) displayTextEdit->setFont(font);
    }
    if (btn == inputPushBtn)
    {
        bool ok;
        QString text = QInputDialog::getText(this,QStringLiteral("輸入對話盒"),QStringLiteral("輸入文字"),QLineEdit::Normal,QDir::home().dirName(),&ok);
        if (ok && !text.isEmpty()) displayTextEdit->setText(text);
    }
    if (btn == pagePushBtn)
    {
        QPrinter printer(QPrinter::HighResolution);
        QPageSetupDialog* dlg = new QPageSetupDialog(&printer,this);
        dlg->setWindowTitle(QStringLiteral("頁面設定話方塊"));
        if (dlg->exec()== QDialog::Accepted)
        {

        }
    }
    if (btn == progressPushBtn)
    {
        QProgressDialog progress("復裝檔案中...","取消", 0,1000,this);
        progress.setWindowTitle("進度對話盒展示");
        progress.show();
        for(int i = 0; i < 10000000; i++){
            progress.setValue(i);
            if(progress.wasCanceled())
            {
                break;
            }
            qDebug()<<i;
        }
    }
    if (btn == printPushBtn)
    {
        QPrinter printer(QPrinter::HighResolution);
        QPrintDialog dialog(&printer,this);
        if (dialog.exec() != QDialog::Accepted)
            return;
    }
    if (btn == textcolorPushBtn)
    {
        qDebug() << "來自顏色對話盒";
        QPalette palette = displayTextEdit->palette();
        const QColor& color = QColorDialog::getColor(palette.color(QPalette::Base),this,"選擇顏色");
        if(color.isValid())
        {
            palette.setColor(QPalette::Text, color);
            displayTextEdit->setPalette(palette);
        }
    }
    //qDebug()<< "點擊按鈕";
}