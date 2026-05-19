#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Movie {
private:
    int id;
    string title;
    string type;
    string genre;
    string country;
    string language;
    float rating;

public:
    Movie() {}

    Movie(int i, string t, string ty, string g,
          string c, string l, float r) {

        id = i;
        title = t;
        type = ty;
        genre = g;
        country = c;
        language = l;
        rating = r;
    }

    int getId() {
        return id;
    }

    string getTitle() {
        return title;
    }

    string getType() {
        return type;
    }

    string getGenre() {
        return genre;
    }

    string getCountry() {
        return country;
    }

    string getLanguage() {
        return language;
    }

    float getRating() {
        return rating;
    }

    void displayMovie() {
        cout << left
             << setw(5) << id
             << setw(25) << title
             << setw(15) << type
             << setw(15) << genre
             << setw(15) << country
             << setw(15) << language
             << setw(10) << rating
             << endl;
    }

    string toFileString() {
        return to_string(id) + "|" +
               title + "|" +
               type + "|" +
               genre + "|" +
               country + "|" +
               language + "|" +
               to_string(rating);
    }
};

class User {
protected:
    string username;
    string password;

public:
    void registerUser() {

        cout << "\nEnter Username: ";
        cin >> username;

        cout << "Enter Password: ";
        cin >> password;

        ofstream fout("users.txt", ios::app);

        fout << username << "|" << password << endl;

        fout.close();

        cout << "\nRegistration Successful!\n";
    }

    bool login() {

        string u, p;
        bool found = false;

        cout << "\nEnter Username: ";
        cin >> u;

        cout << "Enter Password: ";
        cin >> p;

        ifstream fin("users.txt");

        while (getline(fin, username, '|')) {

            getline(fin, password);

            if (username == u && password == p) {
                found = true;
                break;
            }
        }

        fin.close();

        if (found) {
            cout << "\nLogin Successful!\n";
            username = u;
            return true;
        }
        else {
            cout << "\nInvalid Username or Password!\n";
            return false;
        }
    }
};

class Admin : public User {
public:

    void addMovie(vector<Movie>& movies) {

        int id;
        string title, type, genre;
        string country, language;
        float rating;

        cout << "\nEnter ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Title: ";
        getline(cin, title);

        cout << "Enter Type (Movie/Web Series/TV Show): ";
        getline(cin, type);

        cout << "Enter Genre: ";
        getline(cin, genre);

        cout << "Enter Country: ";
        getline(cin, country);

        cout << "Enter Language: ";
        getline(cin, language);

        cout << "Enter Rating: ";
        cin >> rating;

        Movie m(id, title, type, genre,
                country, language, rating);

        movies.push_back(m);

        ofstream fout("movies.txt", ios::app);

        fout << m.toFileString() << endl;

        fout.close();

        cout << "\nContent Added Successfully!\n";
    }
};

class RecommendationEngine {
public:

    void recommendByGenre(vector<Movie>& movies) {

        string favGenre;

        cin.ignore();

        cout << "\nEnter Favorite Genre: ";
        getline(cin, favGenre);

        bool found = false;

        cout << "\nRecommended Content:\n";

        for (auto &m : movies) {

            if (m.getGenre() == favGenre) {
                m.displayMovie();
                found = true;
            }
        }

        if (!found) {
            cout << "No content found!\n";
        }
    }

    void recommendByCountry(vector<Movie>& movies) {

        string country;

        cin.ignore();

        cout << "\nEnter Country: ";
        getline(cin, country);

        bool found = false;

        cout << "\nRecommended Content:\n";

        for (auto &m : movies) {

            if (m.getCountry() == country) {
                m.displayMovie();
                found = true;
            }
        }

        if (!found) {
            cout << "No content found!\n";
        }
    }

    void recommendByLanguage(vector<Movie>& movies) {

        string language;

        cin.ignore();

        cout << "\nEnter Language: ";
        getline(cin, language);

        bool found = false;

        cout << "\nRecommended Content:\n";

        for (auto &m : movies) {

            if (m.getLanguage() == language) {
                m.displayMovie();
                found = true;
            }
        }

        if (!found) {
            cout << "No content found!\n";
        }
    }

    void topRatedMovies(vector<Movie>& movies) {

        bool found = false;

        cout << "\nTop Rated Content:\n";

        for (auto &m : movies) {

            if (m.getRating() >= 8.0) {
                m.displayMovie();
                found = true;
            }
        }

        if (!found) {
            cout << "No top rated content found!\n";
        }
    }
};

void loadMovies(vector<Movie>& movies) {

    ifstream fin("movies.txt");

    string id, title, type, genre;
    string country, language, rating;

    while (getline(fin, id, '|')) {

        getline(fin, title, '|');
        getline(fin, type, '|');
        getline(fin, genre, '|');
        getline(fin, country, '|');
        getline(fin, language, '|');
        getline(fin, rating);

        movies.push_back(
            Movie(
                stoi(id),
                title,
                type,
                genre,
                country,
                language,
                stof(rating)
            )
        );
    }

    fin.close();
}

void displayAllMovies(vector<Movie>& movies) {

    cout << "\n=========================================================================================\n";

    cout << left
         << setw(5) << "ID"
         << setw(25) << "TITLE"
         << setw(15) << "TYPE"
         << setw(15) << "GENRE"
         << setw(15) << "COUNTRY"
         << setw(15) << "LANGUAGE"
         << setw(10) << "RATING"
         << endl;

    cout << "=========================================================================================\n";

    for (auto &m : movies) {
        m.displayMovie();
    }
}

void searchMovie(vector<Movie>& movies) {

    string searchTitle;
    bool found = false;

    cin.ignore();

    cout << "\nEnter Title to Search: ";
    getline(cin, searchTitle);

    for (auto &m : movies) {

        if (m.getTitle() == searchTitle) {

            cout << "\nContent Found:\n";

            m.displayMovie();

            found = true;
        }
    }

    if (!found) {
        cout << "\nContent Not Found!\n";
    }
}

int main() {

    vector<Movie> movies;

    loadMovies(movies);

    User user;
    Admin admin;
    RecommendationEngine recommend;

    int choice;
    bool loggedIn = false;

    do {

        cout << "\n========== CINEMATCH ==========\n";

        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Display All Content\n";
        cout << "4. Search Content\n";
        cout << "5. Recommend By Genre\n";
        cout << "6. Recommend By Country\n";
        cout << "7. Recommend By Language\n";
        cout << "8. Top Rated Content\n";
        cout << "9. Admin Add Content\n";
        cout << "10. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            user.registerUser();
            break;

        case 2:
            loggedIn = user.login();
            break;

        case 3:
            displayAllMovies(movies);
            break;

        case 4:
            searchMovie(movies);
            break;

        case 5:
            if (loggedIn)
                recommend.recommendByGenre(movies);
            else
                cout << "\nPlease Login First!\n";
            break;

        case 6:
            if (loggedIn)
                recommend.recommendByCountry(movies);
            else
                cout << "\nPlease Login First!\n";
            break;

        case 7:
            if (loggedIn)
                recommend.recommendByLanguage(movies);
            else
                cout << "\nPlease Login First!\n";
            break;

        case 8:
            recommend.topRatedMovies(movies);
            break;

        case 9:
            admin.addMovie(movies);
            break;

        case 10:
            cout << "\nThank You for Using CineMatch!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 10);

    return 0;
}