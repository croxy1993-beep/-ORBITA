#include "MainWindow.h"
#include "OnlineFixFetcher.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QMessageBox>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QSettings>
#include <QFileInfo>
#include <QDateTime>
#include <QPair>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("ORBITA - Senin Oyun Dünyan");
    resize(1400, 820);
    setMinimumSize(1200, 700);

    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    root->addWidget(buildSidebar());

    auto *content = new QWidget();
    auto *contentLayout = new QHBoxLayout(content);
    contentLayout->setContentsMargins(20, 20, 20, 20);
    contentLayout->setSpacing(20);

    contentLayout->addWidget(buildCenter(), 1);
    contentLayout->addWidget(buildRightPanel());

    root->addWidget(content, 1);
}

QWidget* MainWindow::buildSidebar() {
    auto *sidebar = new QFrame();
    sidebar->setFixedWidth(220);
    sidebar->setObjectName("sidebar");

    auto *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(16, 24, 16, 24);
    layout->setSpacing(8);

    auto *logo = new QLabel("ORBITA");
    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);
    layout->addWidget(logo);

    auto *sub = new QLabel("Senin Oyun Dünyan");
    sub->setObjectName("logoSub");
    sub->setAlignment(Qt::AlignCenter);
    layout->addWidget(sub);

    layout->addSpacing(24);

    const QStringList items = {
        "Ana Sayfa", "Ücretsiz Oyunlar", "Otomatik Ekleme",
        "Oyun Kütüphanem", "Favoriler", "Bildirimler", "Ayarlar", "Hakkında"
    };

    for (int i = 0; i < items.size(); ++i) {
        auto *btn = new QPushButton(items[i]);
        btn->setObjectName(i == 0 ? "menuSelected" : "menuItem");
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this, [this, i]() { onNavigate(i); });
        layout->addWidget(btn);
    }

    layout->addStretch();

    auto *premium = new QFrame();
    premium->setObjectName("premiumBox");
    auto *pl = new QVBoxLayout(premium);
    pl->addWidget(new QLabel("Premium Özellikler"));
    auto *premiumDesc = new QLabel("Daha fazla avantaj için\nPremium'a yükselt!");
    premiumDesc->setWordWrap(true);
    pl->addWidget(premiumDesc);
    layout->addWidget(premium);

    return sidebar;
}

QWidget* MainWindow::buildCenter() {
    auto *center = new QWidget();
    auto *layout = new QVBoxLayout(center);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Oyun, kategori veya etiket ara...");
    searchEdit->setObjectName("searchEdit");
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    layout->addWidget(searchEdit);

    auto *hero = new QFrame();
    hero->setObjectName("heroBanner");
    hero->setMinimumHeight(200);
    auto *heroLayout = new QVBoxLayout(hero);
    auto *heroTitle = new QLabel("ORBITA");
    heroTitle->setObjectName("heroTitle");
    auto *heroSub = new QLabel("SENİN OYUN DÜNYAN");
    heroSub->setObjectName("heroSub");
    auto *heroDesc = new QLabel("Steam'deki ücretsiz oyunları keşfet,\notomatik olarak kütüphanene ekle!");
    heroDesc->setWordWrap(true);
    auto *heroBtn = new QPushButton("Keşfetmeye Başla");
    heroBtn->setObjectName("heroButton");
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroSub);
    heroLayout->addWidget(heroDesc);
    heroLayout->addWidget(heroBtn);
    heroLayout->addStretch();
    layout->addWidget(hero);

    auto *sectionTitle = new QLabel("Bu Hafta Ücretsiz Oyunlar");
    sectionTitle->setObjectName("sectionTitle");
    layout->addWidget(sectionTitle);

    auto *scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setObjectName("cardScroll");

    auto *cardContainer = new QWidget();
    auto *cardLayout = new QHBoxLayout(cardContainer);
    cardLayout->setSpacing(16);

    const QList<QPair<QString, QString>> games = {
        {"Hogwarts Legacy", "$59.99"},
        {"The Finals", "$39.99"},
        {"Dead Island 2", "$69.99"},
        {"Fallout 76", "$29.99"},
        {"Dying Light", "$29.99"}
    };

    for (const auto &g : games) {
        auto *card = new QFrame();
        card->setObjectName("gameCard");
        card->setFixedSize(200, 260);
        auto *cl = new QVBoxLayout(card);
        auto *img = new QLabel();
        img->setFixedHeight(120);
        img->setStyleSheet("background:#2a1a4a; border-radius:8px;");
        auto *name = new QLabel(g.first);
        name->setObjectName("gameName");
        auto *price = new QLabel(g.second);
        price->setObjectName("gamePrice");
        auto *badge = new QLabel("Ücretsiz");
        badge->setObjectName("freeBadge");
        cl->addWidget(img);
        cl->addWidget(name);
        cl->addWidget(badge);
        cl->addWidget(price);
        cl->addStretch();
        cardLayout->addWidget(card);
    }
    cardLayout->addStretch();

    scroll->setWidget(cardContainer);
    layout->addWidget(scroll, 1);

    return center;
}

QWidget* MainWindow::buildRightPanel() {
    auto *panel = new QFrame();
    panel->setFixedWidth(280);
    panel->setObjectName("rightPanel");

    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(16);

    auto *statusBox = new QFrame();
    statusBox->setObjectName("statusBox");
    auto *sl = new QHBoxLayout(statusBox);
    auto *dot = new QLabel("●");
    dot->setStyleSheet("color:#22c55e; font-size:18px;");
    auto *statusText = new QVBoxLayout();
    statusText->addWidget(new QLabel("Uygulama Aktif"));
    auto *statusDesc = new QLabel("Otomatik ekleme açık");
    statusDesc->setObjectName("statusDesc");
    statusText->addWidget(statusDesc);
    activeToggle = new QPushButton("Açık");
    activeToggle->setCheckable(true);
    activeToggle->setChecked(true);
    activeToggle->setObjectName("toggleBtn");
    connect(activeToggle, &QPushButton::toggled, this, &MainWindow::onToggleActive);
    sl->addWidget(dot);
    sl->addLayout(statusText);
    sl->addStretch();
    sl->addWidget(activeToggle);
    layout->addWidget(statusBox);

    auto *actTitle = new QLabel("Son Etkinlikler");
    actTitle->setObjectName("sectionTitleSmall");
    layout->addWidget(actTitle);

    activityList = new QListWidget();
    activityList->setObjectName("activityList");
    activityList->addItem("The Finals  —  Ücretsiz eklendi!  2 dk önce");
    activityList->addItem("Dead Island 2  —  Ücretsiz eklendi!  5 dk önce");
    activityList->addItem("Fallout 76  —  Ücretsiz eklendi!  12 dk önce");
    layout->addWidget(activityList, 1);

    auto *statBox = new QFrame();
    statBox->setObjectName("statBox");
    auto *stl = new QVBoxLayout(statBox);
    stl->addWidget(new QLabel("Oyun İstatistiklerin"));
    auto *stats = new QLabel("247 Toplam Eklenti\n23 Bu Hafta\n%98 Başarı Oranı");
    stl->addWidget(stats);
    layout->addWidget(statBox);

    return panel;
}

void MainWindow::onNavigate(int index) {
    Q_UNUSED(index);
}

void MainWindow::onSearchTextChanged(const QString &text) {
    Q_UNUSED(text);
}

void MainWindow::onToggleActive(bool checked) {
    activeToggle->setText(checked ? "Açık" : "Kapalı");
}
