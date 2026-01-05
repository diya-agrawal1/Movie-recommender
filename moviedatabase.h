#ifndef MOVIEDATABASE_H
#define MOVIEDATABASE_H

#include <QObject>
#include <QVector>
#include <QHash>
#include "movie.h"
#include "user.h"

class MovieDatabase : public QObject
{
    Q_OBJECT
public:
    explicit MovieDatabase(QObject *parent = nullptr);

    bool loadMovies(const QString &filePath);
    bool loadUsers(const QString &filePath);
    bool saveUsers(const QString &filePath) const;

    const QVector<Movie> &movies() const { return m_movies; }
    QVector<Movie> searchByTitle(const QString &text) const;

    // User management
    bool hasUser(const QString &username) const;
    bool checkCredentials(const QString &username, const QString &password, User &outUser) const;
    bool createUser(const QString &username, const QString &password, User &outUser);
    bool updateUser(const User &user);

    int movieIndexByTitle(const QString &title) const;
    const Movie *movieById(int id) const;

    const QHash<QString, QVector<int>> &genreIndex() const { return m_genreIndex; }

private:
    QVector<Movie> m_movies;
    QHash<QString, int> m_titleToIndex;
    QHash<QString, QVector<int>> m_genreIndex;

    QHash<QString, User> m_users;

    void rebuildIndices();
};

#endif // MOVIEDATABASE_H
