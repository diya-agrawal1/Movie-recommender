#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QCheckBox>
#include "user.h"
#include "moviedatabase.h"
#include "recommender.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(const User &user, MovieDatabase *db, QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void handleRecommendationSelectionChanged();
    void handleSearch();
    void handleSearchSelectionChanged();
    void handleLikedSelectionChanged();
    void handleLike();
    void handleDislike();
    void handleResetPreferences();
    void sortSearchResults();


private:
    MovieDatabase *m_db;
    Recommender *m_recommender;
    User m_user;

    QListWidget *m_recommendationList;
    QListWidget *m_searchResultList;
    QListWidget *m_likedList;
    QLineEdit *m_searchEdit;
    QComboBox *m_sortCombo;
    QComboBox *m_recSortCombo;
    QCheckBox *m_showLikedCheckBox;

    QLabel *m_titleLabel;
    QLabel *m_genreLabel;
    QLabel *m_yearLabel;
    QLabel *m_ratingLabel;
    QTextEdit *m_descriptionEdit;

    QLabel *m_prefLabel;
    QPushButton *m_likeButton;
    QPushButton *m_dislikeButton;
    QPushButton *m_resetButton;

    void refreshRecommendations();
    void refreshLikedMovies();
    void showMovieDetails(const Movie &movie);
    void updatePreferenceLabel();
    Movie currentSelectedMovie() const;
    void saveUser();
};

#endif // MAINWINDOW_H
