
#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QUrlQuery>
#include <QPixmap>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QDir>
#include <QMessageBox>
#include <QDesktopServices>
#include <QSet>

class Orbita : public QMainWindow
{
public:
    Orbita()
    {
        setWindowTitle("ORBITA");
        resize(1350, 850);
        setMinimumSize(1000, 650);

        network = new QNetworkAccessManager(this);

        setupDatabase();
        setupUI();
        searchGames("Counter-Strike");
    }

private:
    QNetworkAccessManager *network;
    QWidget *gameArea;
    QGridLayout *gameGrid;
    QLineEdit *searchInput;
    QLabel *statusLabel;

    QSqlDatabase database;

    int currentPage = 0;

    void setupDatabase()
    {
        QString path =
            QStandardPaths::writableLocation(
                QStandardPaths::AppDataLocation
            );

        QDir().mkpath(path);

        database = QSqlDatabase::addDatabase("QSQLITE");
        database.setDatabaseName(path + "/orbita.db");

        if (!database.open())
        {
            QMessageBox::critical(
                this,
                "ORBITA",
                "Veritabanı açılamadı."
            );
            return;
        }

        QSqlQuery query;

        query.exec(
            "CREATE TABLE IF NOT EXISTS library ("
            "appid TEXT PRIMARY KEY,"
            "name TEXT NOT NULL"
            ")"
        );
    }

    void setupUI()
    {
        QWidget *root = new QWidget;
        setCentralWidget(root);

        root->setStyleSheet(
            "background:#100819;color:white;"
        );

        QHBoxLayout *mainLayout = new QHBoxLayout(root);
        mainLayout->setContentsMargins(0,0,0,0);
        mainLayout->setSpacing(0);

        // SIDEBAR

        QWidget *sidebar = new QWidget;
        sidebar->setFixedWidth(235);
        sidebar->setStyleSheet("background:#090511;");

        QVBoxLayout *side = new QVBoxLayout(sidebar);
        side->setContentsMargins(20,25,20,20);
        side->setSpacing(12);

        QLabel *logo = new QLabel("ORBITA");
        logo->setStyleSheet(
            "font-size:31px;"
            "font-weight:900;"
            "color:#c084fc;"
            "letter-spacing:5px;"
        );

        side->addWidget(logo);

        QLabel *sub = new QLabel("ULTIMATE GAME LIBRARY");
        sub->setStyleSheet(
            "color:#79658e;font-size:10px;"
        );

        side->addWidget(sub);
        side->addSpacing(35);

        addMenu(side, "Ana Sayfa", 0);
        addMenu(side, "Oyunları Keşfet", 0);
        addMenu(side, "Ücretsiz Oyunlar", 1);
        addMenu(side, "Ücretli Oyunlar", 2);
        addMenu(side, "Oyun Kütüphanem", 3);
        addMenu(side, "Favoriler", 4);
        addMenu(side, "FIX Merkezi", 5);
        addMenu(side, "Ayarlar", 6);

        side->addStretch();

        QLabel *version = new QLabel("ORBITA v1.0");
        version->setStyleSheet("color:#75618b;");
        side->addWidget(version);

        mainLayout->addWidget(sidebar);

        // MAIN CONTENT

        QWidget *content = new QWidget;
        QVBoxLayout *layout = new QVBoxLayout(content);

        layout->setContentsMargins(30,25,30,20);
        layout->setSpacing(20);

        QHBoxLayout *top = new QHBoxLayout;

        QLabel *title = new QLabel("Oyunları Keşfet");
        title->setStyleSheet(
            "font-size:27px;font-weight:800;"
        );

        searchInput = new QLineEdit;
        searchInput->setPlaceholderText("Steam'de oyun ara...");
        searchInput->setFixedSize(300,44);

        searchInput->setStyleSheet(
            "QLineEdit {"
            "background:#21152e;"
            "border:1px solid #563477;"
            "border-radius:10px;"
            "padding:10px;"
            "color:white;"
            "}"
            "QLineEdit:focus {"
            "border:1px solid #bb70ff;"
            "}"
        );

        QPushButton *searchButton = new QPushButton("ARA");

        searchButton->setStyleSheet(
            "background:#843cc2;"
            "border-radius:9px;"
            "padding:12px 18px;"
            "font-weight:bold;"
        );

        top->addWidget(title);
        top->addStretch();
        top->addWidget(searchInput);
        top->addWidget(searchButton);

        layout->addLayout(top);

        statusLabel = new QLabel(
            "Steam oyun kataloğuna bağlanılıyor..."
        );

        statusLabel->setStyleSheet("color:#ad8cc9;");
        layout->addWidget(statusLabel);

        QScrollArea *scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);

        gameArea = new QWidget;
        gameGrid = new QGridLayout(gameArea);
        gameGrid->setSpacing(18);
        gameGrid->setAlignment(Qt::AlignTop);

        scroll->setWidget(gameArea);
        layout->addWidget(scroll);

        mainLayout->addWidget(content);

        connect(
            searchButton,
            &QPushButton::clicked,
            this,
            [this]()
            {
                searchGames(searchInput->text());
            }
        );

        connect(
            searchInput,
            &QLineEdit::returnPressed,
            this,
            [this]()
            {
                searchGames(searchInput->text());
            }
        );

        setStyleSheet(
            "QPushButton {color:white;}"
        );
    }

    void addMenu(
        QVBoxLayout *layout,
        const QString &name,
        int page
    )
    {
        QPushButton *button = new QPushButton(name);

        button->setCursor(Qt::PointingHandCursor);
        button->setFixedHeight(43);

        button->setStyleSheet(
            "QPushButton {"
            "text-align:left;"
            "padding-left:13px;"
            "border:none;"
            "border-radius:8px;"
            "color:#c7b6d9;"
            "background:transparent;"
            "}"
            "QPushButton:hover {"
            "background:#2b193b;"
            "color:#d8aaff;"
            "}"
        );

        layout->addWidget(button);

        connect(
            button,
            &QPushButton::clicked,
            this,
            [this,page,name]()
            {
                if (page == 3)
                    showLibrary();
                else if (page == 5)
                    showFix();
                else if (page == 4)
                    showMessage(
                        "Favoriler",
                        "Favori sistemi sonraki aşamada eklenecek."
                    );
                else if (page == 6)
                    showMessage(
                        "Ayarlar",
                        "ORBITA ayarları sonraki aşamada eklenecek."
                    );
                else
                {
                    currentPage = page;

                    if (page == 1)
                        showMessage(
                            "Ücretsiz Oyunlar",
                            "Ücretsiz oyun filtreleme modülü sonraki aşamada bağlanacak."
                        );
                    else if (page == 2)
                        showMessage(
                            "Ücretli Oyunlar",
                            "Ücretli oyun filtreleme modülü sonraki aşamada bağlanacak."
                        );
                    else
                        searchGames("Counter-Strike");
                }
            }
        );
    }

    void clearCards()
    {
        while (QLayoutItem *item = gameGrid->takeAt(0))
        {
            if (item->widget())
                item->widget()->deleteLater();

            delete item;
        }
    }

    void searchGames(const QString &term)
    {
        if (term.trimmed().isEmpty())
            return;

        clearCards();

        statusLabel->setText("Steam kataloğu aranıyor...");

        QUrl url(
            "https://store.steampowered.com/api/storesearch/"
        );

        QUrlQuery query;
        query.addQueryItem("term", term);
        query.addQueryItem("l", "turkish");
        query.addQueryItem("cc", "tr");

        url.setQuery(query);

        QNetworkRequest request(url);
        request.setHeader(
            QNetworkRequest::UserAgentHeader,
            "ORBITA/1.0"
        );

        QNetworkReply *reply = network->get(request);

        connect(
            reply,
            &QNetworkReply::finished,
            this,
            [this,reply]()
            {
                if (reply->error() != QNetworkReply::NoError)
                {
                    statusLabel->setText(
                        "Bağlantı hatası: " + reply->errorString()
                    );

                    reply->deleteLater();
                    return;
                }

                QJsonDocument document =
                    QJsonDocument::fromJson(reply->readAll());

                QJsonArray items =
                    document.object().value("items").toArray();

                reply->deleteLater();

                if (items.isEmpty())
                {
                    statusLabel->setText(
                        "Oyun bulunamadı."
                    );
                    return;
                }

                int column = 0;
                int row = 0;

                for (const QJsonValue &value : items)
                {
                    QJsonObject game = value.toObject();

                    QString name =
                        game.value("name").toString();

                    QString appid =
                        QString::number(
                            game.value("id").toInt()
                        );

                    QString image =
                        game.value("tiny_image").toString();

                    if (name.isEmpty() || appid == "0")
                        continue;

                    QWidget *card = createCard(
                        name,
                        appid,
                        image
                    );

                    gameGrid->addWidget(
                        card,
                        row,
                        column
                    );

                    column++;

                    if (column >= 3)
                    {
                        column = 0;
                        row++;
                    }
                }

                statusLabel->setText(
                    QString::number(items.size()) +
                    " oyun bulundu."
                );
            }
        );
    }

    QWidget *createCard(
        const QString &name,
        const QString &appid,
        const QString &imageUrl
    )
    {
        QFrame *card = new QFrame;

        card->setMinimumSize(220,260);

        card->setStyleSheet(
            "QFrame {"
            "background:#20142d;"
            "border:1px solid #49305e;"
            "border-radius:12px;"
            "}"
        );

        QVBoxLayout *layout = new QVBoxLayout(card);

        QLabel *cover = new QLabel("ORBITA");
        cover->setFixedHeight(115);
        cover->setAlignment(Qt::AlignCenter);

        cover->setStyleSheet(
            "background:#302044;"
            "color:#c084fc;"
            "font-size:23px;"
            "font-weight:bold;"
            "border:none;"
        );

        layout->addWidget(cover);

        QLabel *title = new QLabel(name);
        title->setWordWrap(true);

        title->setStyleSheet(
            "font-size:15px;"
            "font-weight:bold;"
            "border:none;"
        );

        QLabel *id = new QLabel("Steam App ID: " + appid);
        id->setStyleSheet(
            "color:#a88abf;font-size:10px;border:none;"
        );

        QPushButton *add = new QPushButton(
            "Kütüphaneme Ekle"
        );

        add->setStyleSheet(
            "background:#873bc7;"
            "border-radius:8px;"
            "padding:10px;"
            "font-weight:bold;"
        );

        QPushButton *store = new QPushButton(
            "Steam Mağazasında Gör"
        );

        store->setStyleSheet(
            "background:#352343;"
            "border:1px solid #62437d;"
            "border-radius:8px;"
            "padding:8px;"
        );

        layout->addWidget(title);
        layout->addWidget(id);
        layout->addStretch();
        layout->addWidget(add);
        layout->addWidget(store);

        connect(
            add,
            &QPushButton::clicked,
            this,
            [this,name,appid]()
            {
                QSqlQuery query;

                query.prepare(
                    "INSERT OR IGNORE INTO library "
                    "(appid,name) VALUES (?,?)"
                );

                query.addBindValue(appid);
                query.addBindValue(name);

                if (query.exec())
                {
                    QMessageBox::information(
                        this,
                        "ORBITA",
                        name +
                        " yerel ORBITA kütüphanene eklendi."
                    );
                }
            }
        );

        connect(
            store,
            &QPushButton::clicked,
            this,
            [appid]()
            {
                QDesktopServices::openUrl(
                    QUrl(
                        "https://store.steampowered.com/app/"
                        + appid + "/"
                    )
                );
            }
        );

        if (!imageUrl.isEmpty())
        {
            QNetworkReply *imageReply =
                network->get(QNetworkRequest(QUrl(imageUrl)));

            connect(
                imageReply,
                &QNetworkReply::finished,
                this,
                [cover,imageReply]()
                {
                    QPixmap pixmap;
                    pixmap.loadFromData(imageReply->readAll());

                    if (!pixmap.isNull())
                    {
                        cover->setPixmap(
                            pixmap.scaled(
                                cover->size(),
                                Qt::KeepAspectRatioByExpanding,
                                Qt::SmoothTransformation
                            )
                        );
                    }

                    imageReply->deleteLater();
                }
            );
        }

        return card;
    }

    void showLibrary()
    {
        clearCards();

        statusLabel->setText("Yerel oyun kütüphanen");

        QSqlQuery query(
            "SELECT appid,name FROM library ORDER BY name"
        );

        int column = 0;
        int row = 0;

        while (query.next())
        {
            QString appid = query.value(0).toString();
            QString name = query.value(1).toString();

            QWidget *card = createCard(
                name,
                appid,
                ""
            );

            gameGrid->addWidget(card,row,column);

            column++;

            if (column >= 3)
            {
                column = 0;
                row++;
            }
        }
    }

    void showFix()
    {
        QMessageBox::information(
            this,
            "ORBITA FIX",
            "FIX Merkezi\n\n"
            "Bu modülde izinli oyun dosyalarının "
            "kontrolü ve onarımı geliştirilecek."
        );
    }

    void showMessage(
        const QString &title,
        const QString &message
    )
    {
        QMessageBox::information(
            this,
            title,
            message
        );
    }
};

int main(int argc,char *argv[])
{
    QApplication app(argc,argv);

    app.setApplicationName("ORBITA");
    app.setOrganizationName("ORBITA");

    Orbita window;
    window.show();

    return app.exec();
}
