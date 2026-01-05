#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

MainWindow::MainWindow(const User &user, MovieDatabase *db, QWidget *parent)
    : QMainWindow(parent),
      m_db(db),
      m_recommender(new Recommender(db, this)),
      m_user(user)
{
    setWindowTitle(QString("Movie Recommender - %1").arg(m_user.username));
    resize(1100, 650);

    auto *central = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(central);

    // Left: recommendations and search results
    auto *leftLayout = new QVBoxLayout();

    auto *recTopLayout = new QHBoxLayout();
    auto *recLabel = new QLabel("Recommended for you:", central);
    m_showLikedCheckBox = new QCheckBox("Show liked", central);
    m_showLikedCheckBox->setChecked(false);   // default = hide liked movies

    m_recSortCombo = new QComboBox(central);
    m_recSortCombo->addItem("Most Recommended");
    m_recSortCombo->addItem("Title (A–Z)");
    m_recSortCombo->addItem("Title (Z–A)");
    m_recSortCombo->addItem("Year (Newest)");
    m_recSortCombo->addItem("Year (Oldest)");
    m_recSortCombo->addItem("Genre (A–Z)");

    recTopLayout->addWidget(recLabel);
    recTopLayout->addStretch();
    recTopLayout->addWidget(m_showLikedCheckBox);
    recTopLayout->addWidget(m_recSortCombo);

    connect(m_showLikedCheckBox, &QCheckBox::stateChanged,
        this, &MainWindow::refreshRecommendations);

    m_recommendationList = new QListWidget(central);
    connect(m_recSortCombo, &QComboBox::currentIndexChanged,
        this, &MainWindow::refreshRecommendations);

    m_recommendationList->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(m_recommendationList, &QListWidget::currentRowChanged,
            this, &MainWindow::handleRecommendationSelectionChanged);

    auto *searchTopLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(central);
    m_searchEdit->setPlaceholderText("Search...");
    auto *searchButton = new QPushButton("Search", central);

    // NEW: sorting combo
    m_sortCombo = new QComboBox(central);
    m_sortCombo->addItem("Title (A–Z)");
    m_sortCombo->addItem("Title (Z–A)");
    m_sortCombo->addItem("Year (Newest)");
    m_sortCombo->addItem("Year (Oldest)");
    m_sortCombo->addItem("Genre (A–Z)");

    searchTopLayout->addWidget(m_searchEdit);
    searchTopLayout->addWidget(searchButton);
    searchTopLayout->addWidget(m_sortCombo);

    connect(m_sortCombo, &QComboBox::currentIndexChanged,
        this, &MainWindow::sortSearchResults);
    connect(searchButton, &QPushButton::clicked,
            this, &MainWindow::handleSearch);

    auto *searchLabel = new QLabel("Search results:", central);
    m_searchResultList = new QListWidget(central);
    m_searchResultList->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(m_searchResultList, &QListWidget::currentRowChanged,
            this, &MainWindow::handleSearchSelectionChanged);

    leftLayout->addLayout(recTopLayout);
    leftLayout->addWidget(m_recommendationList, 2);
    leftLayout->addLayout(searchTopLayout);
    leftLayout->addWidget(searchLabel);
    leftLayout->addWidget(m_searchResultList, 1);

    // Right: details + liked movies + buttons
    auto *rightLayout = new QVBoxLayout();

    m_titleLabel = new QLabel("Title:", central);
    m_genreLabel = new QLabel("Genre:", central);
    m_yearLabel = new QLabel("Year:", central);
    m_ratingLabel = new QLabel("Rating:", central);

    m_descriptionEdit = new QTextEdit(central);
    m_descriptionEdit->setReadOnly(true);
    m_descriptionEdit->setMinimumHeight(200);

    // NEW: liked movies list
    auto *likedLabel = new QLabel("Liked movies:", central);
    m_likedList = new QListWidget(central);
    m_likedList->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(m_likedList, &QListWidget::currentRowChanged,
            this, &MainWindow::handleLikedSelectionChanged);

    m_prefLabel = new QLabel("Your genre preferences: (none yet)", central);

    auto *buttonLayout = new QHBoxLayout();
    m_likeButton = new QPushButton("Like", central);
    m_dislikeButton = new QPushButton("Dislike", central);
    m_resetButton = new QPushButton("Reset preferences", central);

    buttonLayout->addWidget(m_likeButton);
    buttonLayout->addWidget(m_dislikeButton);
    buttonLayout->addWidget(m_resetButton);

    connect(m_likeButton, &QPushButton::clicked,
            this, &MainWindow::handleLike);
    connect(m_dislikeButton, &QPushButton::clicked,
            this, &MainWindow::handleDislike);
    connect(m_resetButton, &QPushButton::clicked,
            this, &MainWindow::handleResetPreferences);

    rightLayout->addWidget(m_titleLabel);
    rightLayout->addWidget(m_genreLabel);
    rightLayout->addWidget(m_yearLabel);
    rightLayout->addWidget(m_ratingLabel);
    rightLayout->addWidget(new QLabel("Description:", central));
    rightLayout->addWidget(m_descriptionEdit);
    rightLayout->addWidget(likedLabel);
    rightLayout->addWidget(m_likedList, 1);
    rightLayout->addWidget(m_prefLabel);
    rightLayout->addLayout(buttonLayout);

    mainLayout->addLayout(leftLayout, 2);
    mainLayout->addLayout(rightLayout, 3);

    central->setLayout(mainLayout);
    setCentralWidget(central);

    refreshRecommendations();
    refreshLikedMovies();
}

MainWindow::~MainWindow()
{
    saveUser();
}

void MainWindow::refreshRecommendations()
{
    m_recommendationList->clear();

    QVector<ScoredMovie> recs = m_recommender->recommendForUser(m_user, 30);
    // Optionally remove liked movies
    if (!m_showLikedCheckBox->isChecked()) {
        QVector<ScoredMovie> filtered;
        for (const ScoredMovie &sm : recs) {
            int id = sm.movie.id;
            // Skip liked movies
            if (m_user.movieRatings.contains(id) && m_user.movieRatings[id] == +1)
                continue;
            filtered.push_back(sm);
        }
        recs = filtered;
    }

    // Determine selected sorting
    int s = m_recSortCombo ? m_recSortCombo->currentIndex() : 0;

    // Apply sorting
    std::sort(recs.begin(), recs.end(), [&](const ScoredMovie &a, const ScoredMovie &b) {
        switch (s) {
        case 0:  // Most Recommended
            return a.score > b.score;

        case 1:  // Title (A–Z)
            return a.movie.title.toLower() < b.movie.title.toLower();

        case 2:  // Title (Z–A)
            return a.movie.title.toLower() > b.movie.title.toLower();

        case 3:  // Year (Newest)
            return a.movie.year > b.movie.year;

        case 4:  // Year (Oldest)
            return a.movie.year < b.movie.year;

        case 5:  // Genre (A–Z)
            return a.movie.genre.toLower() < b.movie.genre.toLower();
        }
        return false;
    });

    // Populate list
    for (const ScoredMovie &sm : recs) {
        const Movie &m = sm.movie;

        auto *item = new QListWidgetItem(m.title, m_recommendationList);
        item->setData(Qt::UserRole, m.id);
    }

    if (m_recommendationList->count() > 0) {
        m_recommendationList->setCurrentRow(0);
    }

    updatePreferenceLabel();
}

void MainWindow::refreshLikedMovies()
{
    m_likedList->clear();

    // Go through movieRatings hash, pick movies with +1
    for (auto it = m_user.movieRatings.constBegin();
         it != m_user.movieRatings.constEnd(); ++it) {
        if (it.value() != +1)
            continue;

        int id = it.key();
        const Movie *m = m_db->movieById(id);
        if (!m) continue;

        auto *item = new QListWidgetItem(m->title, m_likedList);
        item->setData(Qt::UserRole, m->id);
    }
}

void MainWindow::showMovieDetails(const Movie &movie)
{
    m_titleLabel->setText("Title: " + movie.title);
    m_genreLabel->setText("Genre: " + movie.genre);
    m_yearLabel->setText(QString("Year: %1").arg(movie.year));
    m_ratingLabel->setText(QString("Rating: %1/10").arg(movie.rating, 0, 'f', 1));
    m_descriptionEdit->setPlainText(movie.description);
}

void MainWindow::updatePreferenceLabel()
{
    if (m_user.genrePreference.isEmpty()) {
        m_prefLabel->setText("Your genre preferences: (none yet)");
        return;
    }

    QStringList parts;
    for (auto it = m_user.genrePreference.constBegin();
         it != m_user.genrePreference.constEnd(); ++it) {
        parts << QString("%1 (%2)").arg(it.key()).arg(it.value());
    }
    m_prefLabel->setText("Your genre preferences: " + parts.join(", "));
}

Movie MainWindow::currentSelectedMovie() const
{
    QListWidgetItem *item = nullptr;

    if (m_searchResultList->currentRow() >= 0) {
        item = m_searchResultList->currentItem();
    } else if (m_recommendationList->currentRow() >= 0) {
        item = m_recommendationList->currentItem();
    } else if (m_likedList->currentRow() >= 0) {
        item = m_likedList->currentItem();
    }

    Movie empty;
    if (!item) return empty;

    int id = item->data(Qt::UserRole).toInt();
    const Movie *m = m_db->movieById(id);
    if (!m) return empty;
    return *m;
}

void MainWindow::handleRecommendationSelectionChanged()
{
    int row = m_recommendationList->currentRow();
    if (row < 0) return;

    QListWidgetItem *item = m_recommendationList->item(row);
    int id = item->data(Qt::UserRole).toInt();
    const Movie *m = m_db->movieById(id);
    if (m) {
        showMovieDetails(*m);
    }
}

void MainWindow::handleSearch()
{
    m_searchResultList->clear();

    const QString query = m_searchEdit->text();
    QVector<Movie> results = m_db->searchByTitle(query);

    for (const Movie &m : results) {
    auto *item = new QListWidgetItem(m.title, m_searchResultList);
    item->setData(Qt::UserRole, m.id);
    }
    // sort after loading the results
    sortSearchResults();
}

void MainWindow::handleSearchSelectionChanged()
{
    int row = m_searchResultList->currentRow();
    if (row < 0) return;

    QListWidgetItem *item = m_searchResultList->item(row);
    int id = item->data(Qt::UserRole).toInt();
    const Movie *m = m_db->movieById(id);
    if (m) {
        showMovieDetails(*m);
    }
}

void MainWindow::handleLikedSelectionChanged()
{
    int row = m_likedList->currentRow();
    if (row < 0) return;

    QListWidgetItem *item = m_likedList->item(row);
    int id = item->data(Qt::UserRole).toInt();
    const Movie *m = m_db->movieById(id);
    if (m) {
        showMovieDetails(*m);
    }
}

void MainWindow::handleLike()
{
    Movie m = currentSelectedMovie();
    if (m.id < 0) return;

    m_recommender->applyLike(m_user, m);
    refreshRecommendations();
    refreshLikedMovies();
}

void MainWindow::handleDislike()
{
    Movie m = currentSelectedMovie();
    if (m.id < 0) return;

    m_recommender->applyDislike(m_user, m);
    refreshRecommendations();
    refreshLikedMovies();
}

void MainWindow::handleResetPreferences()
{
    m_user.genrePreference.clear();
    m_user.movieRatings.clear();
    refreshRecommendations();
    refreshLikedMovies();
}

void MainWindow::saveUser()
{
    m_db->updateUser(m_user);
    // Saving to disk is triggered from main.cpp after app.exec().
}

void MainWindow::sortSearchResults()
{
    // Collect movies from the list
    QVector<Movie> items;

    for (int i = 0; i < m_searchResultList->count(); ++i) {
        QListWidgetItem *item = m_searchResultList->item(i);
        int id = item->data(Qt::UserRole).toInt();

        const Movie *m = m_db->movieById(id);
        if (m) {
            items.push_back(*m);
        }
    }

    int s = m_sortCombo->currentIndex();

    // SORT
    std::sort(items.begin(), items.end(), [&](const Movie &a, const Movie &b) {
        switch (s) {
        case 0: return a.title.toLower() < b.title.toLower();  // A–Z
        case 1: return a.title.toLower() > b.title.toLower();  // Z–A
        case 2: return a.year > b.year;                        // Newest first
        case 3: return a.year < b.year;                        // Oldest first
        case 4: return a.genre.toLower() < b.genre.toLower();  // Genre A–Z
        }
        return false;
    });

    // UPDATE LIST
    m_searchResultList->clear();
    for (const Movie &m : items) {
        auto *item = new QListWidgetItem(m.title, m_searchResultList);
        item->setData(Qt::UserRole, m.id);
    }

    if (m_searchResultList->count() > 0)
        m_searchResultList->setCurrentRow(0);
}

