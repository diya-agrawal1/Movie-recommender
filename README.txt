Movie Recommender System (Qt 6.9.3 + C++)
========================================

This is a *data-structures focused* movie recommender system with a Qt Widgets GUI.
It is designed to compile cleanly with Qt 6.9.3 using qmake and MinGW 64-bit.

Data structures you can explain
-------------------------------
1. Hash Tables (QHash)
   - username  -> User
   - title     -> movie index
   - genre     -> list of movie indices
   - user.genrePreference : genre -> preference score
   - user.movieRatings    : movieId -> like/dislike

2. Dynamic Arrays (QVector)
   - master list of movies
   - list of indices for each genre
   - recommendation result list

3. Heap / Priority Queue (std::priority_queue)
   - used to get the TOP-K recommended movies according to a custom score.

4. File I/O
   - data/movies.csv  : movie catalogue (title;genre;year;rating;description)
   - data/users.txt   : simple user database (username;password)

Features
--------
- Login window
  * Existing user login (username + password)
  * "Sign Up" to create a new user
  * If users.txt does not exist on first run, a default user is created:
        username: admin
        password: admin

- Main window
  * List of recommended movies for the logged-in user
  * Search box (filter movies by title substring)
  * Movie details panel (title, genre, year, rating, description)
  * Buttons: Like, Dislike, Reset Preferences
  * Label showing your accumulated genre preferences

- Recommendation logic
  * Score(movie, user) = rating + 0.7 * genrePreference + 3 * explicitMovieRating
    where explicitMovieRating is -1 (dislike) or +1 (like).
  * Uses a max-heap (priority_queue) to pick the highest scoring movies.

HOW TO BUILD AND RUN (Qt Creator + qmake)
----------------------------------------
1. Extract this zip file to some folder (for example: C:\Users\hp\Downloads\movie_recommender_full_qt6).
2. Open Qt Creator.
3. Choose "Open Project..." and select: MovieRecommenderQt.pro (inside the extracted folder).
4. Configure a kit that uses: Desktop Qt 6.9.3 MinGW 64-bit.
5. Build the project (Ctrl+B). Qt Creator will create a *build folder* like:
       build-MovieRecommenderQt-Desktop_Qt_6_9_3_MinGW_64_bit-Debug

6. Make sure the **data** folder is visible to the executable.
   The program automatically searches these locations for movies.csv:

     a) <build-folder>/data/movies.csv
     b) <build-folder>/../data/movies.csv
     c) <build-folder>/../../data/movies.csv

   So you have two easy options:

     Option 1 (recommended for you, already tested):
         - Copy the whole `data` folder from the project into the build folder, for example:
             From:  C:\Users\hp\Downloads\movie_recommender_full_qt6\data
             To:    C:\Users\hp\Downloads\movie_recommender_full_qt6\build-...-Debug\data

     Option 2:
         - Keep the `data` folder in the project root (where the .pro file is).
           The fallback search will usually still find it via ..\data\movies.csv.

7. Run the project (Ctrl+R).
8. Login with:
       username: admin
       password: admin
   or click "Sign Up" and create a new user.

After you run it once, data/users.txt will appear in the build folder and will store
any accounts you created.
