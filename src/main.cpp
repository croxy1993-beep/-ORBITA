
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
#include <QSettings>
#include <QDesktopServices>
#include <QUrl>
#include <QMessageBox>
#include <QStringList>

struct Game
{
    QString name;
    QString appId;
    QString category;
    QString type;
};

class Orbita : public QMainWindow
{
    Q_OBJECT

public:
    Orbita(QWidget *parent = nullptr)
        : QMainWindow(parent)
    {
        setWindowTitle("ORBITA");
        resize(1250, 780);
        setMinimumSize(950, 600);

        settings = new QSettings(
            "ORBITA",
            "GameLauncher"
        );

        games = {
            {"Counter-Strike 2", "730", "FPS", "Ücretsiz"},
            {"Dota 2", "570", "MOBA", "Ücretsiz"},
            {"Apex Legends", "1172470", "FPS", "Ücretsiz"},
            {"Warframe", "230410", "Aksiyon", "Ücretsiz"},
            {"PUBG: BATTLEGROUNDS", "578080", "Battle Royale", "Ücretsiz"},
            {"Cyberpunk 2077", "1091500", "RPG", "Ücretli"},
            {"ELDEN RING", "1245620", "RPG", "Ücretli"},
            {"Grand Theft Auto V", "271590", "Aksiyon", "Ücretli"},
            {"Red Dead Redemption 2", "1174180", "Aksiyon", "Ücretli"},
            {"The Witcher 3", "292030", "RPG", "Ücretli"},
            {"Portal 2", "620", "Bulmaca", "Ücretli"},
            {"Left 4 Dead 2", "550", "Aksiyon", "Ücretli"}
        };

        currentPage = "Keşfet";

        setupInterface();
        showGames();
    }

private:

    QWidget *central;
    QWidget *catalogWidget;
    QVBoxLayout *catalogLayout;

    QLineEdit *searchBox;
    QLabel *pageTitle;

    QSettings *settings;

    QList<Game> games;
    QString currentPage;

    void setupInterface()
    {
        central = new QWidget;
        setCentralWidget(central);

        QHBoxLayout *mainLayout =
            new QHBoxLayout(central);

        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);

        // SOL MENÜ

        QWidget *sidebar = new QWidget;
        sidebar->setFixedWidth(230);
        sidebar->setStyleSheet(
            "background:#0d0818;"
        );

        QVBoxLayout *sideLayout =
            new QVBoxLayout(sidebar);

        sideLayout->setContentsMargins(20, 25, 20, 20);
        sideLayout->setSpacing(12);

        QLabel *logo = new QLabel("ORBITA");
        logo->setStyleSheet(
            "color:#c084fc;"
            "font-size:30px;"
            "font-weight:900;"
            "letter-spacing:4px;"
        );

        sideLayout->addWidget(logo);

        QLabel *subtitle =
            new QLabel("ULTIMATE GAME LIBRARY");

        subtitle->setStyleSheet(
            "color:#75668d;"
            "font-size:10px;"
            "letter-spacing:2px;"
        );

        sideLayout->addWidget(subtitle);
        sideLayout->addSpacing(30);

        addMenuButton(sideLayout, "Keşfet");
        addMenuButton(sideLayout, "Ücretsiz Oyunlar");
        addMenuButton(sideLayout, "Ücretli Oyunlar");
        addMenuButton(sideLayout, "Oyun Kütüphanem");

        sideLayout->addStretch();

        QLabel *version =
            new QLabel("ORBITA v1.0.0");

        version->setStyleSheet(
            "color:#625476;"
            "font-size:11px;"
        );

        sideLayout->addWidget(version);

        mainLayout->addWidget(sidebar);

        // ANA ALAN

        QWidget *content = new QWidget;

        content->setStyleSheet(
            "background:#100a1d;"
        );

        QVBoxLayout *contentLayout =
            new QVBoxLayout(content);

        contentLayout->setContentsMargins(30, 25, 30, 25);
        contentLayout->setSpacing(20);

        // ÜST BAR

        QHBoxLayout *topLayout =
            new QHBoxLayout;

        pageTitle = new QLabel("Oyunları Keşfet");

        pageTitle->setStyleSheet(
            "color:white;"
            "font-size:27px;"
            "font-weight:800;"
        );

        searchBox = new QLineEdit;

        searchBox->setPlaceholderText(
            "Oyun ara..."
        );

        searchBox->setFixedWidth(280);
        searchBox->setFixedHeight(42);

        searchBox->setStyleSheet(
            "QLineEdit {"
            "background:#1d142e;"
            "border:1px solid #493064;"
            "border-radius:10px;"
            "padding:8px 14px;"
            "color:white;"
            "font-size:13px;"
            "}"
            "QLineEdit:focus {"
            "border:1px solid #a855f7;"
            "}"
        );

        topLayout->addWidget(pageTitle);
        topLayout->addStretch();
        topLayout->addWidget(searchBox);

        contentLayout->addLayout(topLayout);

        // OYUN KATALOĞU

        QScrollArea *scroll = new QScrollArea;

        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);

        catalogWidget = new QWidget;

        catalogLayout = new QVBoxLayout(catalogWidget);
        catalogLayout->setAlignment(Qt::AlignTop);

        scroll->setWidget(catalogWidget);

        contentLayout->addWidget(scroll);

        mainLayout->addWidget(content);

        connect(
            searchBox,
            &QLineEdit::textChanged,
            this,
            [this]() { showGames(); }
        );

        setStyleSheet(
            "QMainWindow { background:#100a1d; }"
        );
    }

    void addMenuButton(
        QVBoxLayout *layout,
        const QString &name
    )
    {
        QPushButton *button =
            new QPushButton(name);

        button->setCursor(Qt::PointingHandCursor);
        button->setFixedHeight(43);

        button->setStyleSheet(
            "QPushButton {"
            "background:transparent;"
            "color:#b7a8cb;"
            "border:none;"
            "border-radius:9px;"
            "text-align:left;"
            "padding-left:14px;"
            "font-size:13px;"
            "}"
            "QPushButton:hover {"
            "background:#261638;"
            "color:#d8b4fe;"
            "}"
        );

        layout->addWidget(button);

        connect(
            button,
            &QPushButton::clicked,
            this,
            [this, name]()
            {
                currentPage = name;

                if (name == "Keşfet")
                    pageTitle->setText("Oyunları Keşfet");
                else
                    pageTitle->setText(name);

                showGames();
            }
        );
    }

    void showGames()
    {
        while (QLayoutItem *item =
            catalogLayout->takeAt(0))
        {
            if (item->widget())
                delete item->widget();

            delete item;
        }

        QString query =
            searchBox->text().trimmed();

        QStringList library =
            settings->value("library").toStringList();

        QGridLayout *grid =
            new QGridLayout;

        grid->setSpacing(18);

        int column = 0;
        int row = 0;

        for (const Game &game : games)
        {
            bool matchesSearch =
                game.name.contains(
                    query,
                    Qt::CaseInsensitive
                );

            bool matchesPage = true;

            if (currentPage == "Ücretsiz Oyunlar")
                matchesPage = game.type == "Ücretsiz";

            else if (currentPage == "Ücretli Oyunlar")
                matchesPage = game.type == "Ücretli";

            else if (currentPage == "Oyun Kütüphanem")
                matchesPage = library.contains(game.appId);

            if (!matchesSearch || !matchesPage)
                continue;

            QWidget *card = createGameCard(
                game,
                library.contains(game.appId)
            );

            grid->addWidget(card, row, column);

            column++;

            if (column >= 3)
            {
                column = 0;
                row++;
            }
        }

        catalogLayout->addLayout(grid);
        catalogLayout->addStretch();
    }

    QWidget *createGameCard(
        const Game &game,
        bool added
    )
    {
        QFrame *card = new QFrame;

        card->setMinimumSize(210, 175);

        card->setStyleSheet(
            "QFrame {"
            "background:#1b112b;"
            "border:1px solid #38234e;"
            "border-radius:13px;"
            "}"
        );

        QVBoxLayout *layout =
            new QVBoxLayout(card);

        layout->setContentsMargins(16, 15, 16, 15);
        layout->setSpacing(9);

        QLabel *icon = new QLabel("🎮");

        icon->setStyleSheet(
            "font-size:30px;"
            "border:none;"
        );

        QLabel *title =
            new QLabel(game.name);

        title->setWordWrap(true);

        title->setStyleSheet(
            "color:white;"
            "font-size:16px;"
            "font-weight:800;"
            "border:none;"
        );

        QLabel *info = new QLabel(
            game.category + "  |  " + game.type
        );

        info->setStyleSheet(
            "color:#ad91c9;"
            "font-size:11px;"
            "border:none;"
        );

        QPushButton *addButton =
            new QPushButton(
                added ? "Kütüphanede" :
                        "Kütüphaneme Ekle"
            );

        addButton->setEnabled(!added);

        addButton->setCursor(Qt::PointingHandCursor);

        addButton->setStyleSheet(
            "QPushButton {"
            "background:#8539cf;"
            "color:white;"
            "border:none;"
            "border-radius:8px;"
            "padding:9px;"
            "font-weight:bold;"
            "}"
            "QPushButton:hover {"
            "background:#a855f7;"
            "}"
            "QPushButton:disabled {"
            "background:#342442;"
            "color:#a99bbd;"
            "}"
        );

        QPushButton *storeButton =
            new QPushButton("Steam Mağazasında Gör");

        storeButton->setStyleSheet(
            "QPushButton {"
            "background:transparent;"
            "color:#c4a5e8;"
            "border:1px solid #493064;"
            "border-radius:8px;"
            "padding:7px;"
            "}"
            "QPushButton:hover {"
            "background:#30203e;"
            "}"
        );

        layout->addWidget(icon);
        layout->addWidget(title);
        layout->addWidget(info);
        layout->addStretch();
        layout->addWidget(addButton);
        layout->addWidget(storeButton);

        connect(
            addButton,
            &QPushButton::clicked,
            this,
            [this, game]()
            {
                addToLibrary(game);
            }
        );

        connect(
            storeButton,
            &QPushButton::clicked,
            this,
            [game]()
            {
                QString url =
                    "https://store.steampowered.com/app/"
                    + game.appId + "/";

                QDesktopServices::openUrl(QUrl(url));
            }
        );

        return card;
    }

    void addToLibrary(const Game &game)
    {
        QStringList library =
            settings->value("library").toStringList();

        if (!library.contains(game.appId))
        {
            library.append(game.appId);

            settings->setValue(
                "library",
                library
            );

            QMessageBox::information(
                this,
                "ORBITA",
                game.name +
                " ORBITA kütüphanesine eklendi."
            );
        }

        showGames();
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("ORBITA");

    Orbita window;
    window.show();

    return app.exec();
}

#include "main.moc"
