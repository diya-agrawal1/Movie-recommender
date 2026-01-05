#ifndef MOVIE_H
#define MOVIE_H

#include <QString>

struct Movie
{
    int id = -1;          // internal index
    QString title;
    QString genre;
    int year = 0;
    double rating = 0.0;  // IMDB-like rating 0–10
    QString description;
};

#endif // MOVIE_H
