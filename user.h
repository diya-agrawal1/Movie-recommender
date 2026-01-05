#ifndef USER_H
#define USER_H

#include <QString>
#include <QHash>

// User model using hash tables for preferences and ratings.
struct User
{
    QString username;
    QString password;  // Plaintext for simplicity in a classroom project.

    // genre -> preference score (likes - dislikes)
    QHash<QString, int> genrePreference;

    // movie id -> rating (-1 dislike, +1 like)
    QHash<int, int> movieRatings;
};

#endif // USER_H
