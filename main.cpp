#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Store incoming API response
size_t writeCallback(char* data, size_t size,
                     size_t nmemb, void* userdata)
{
    size_t totalSize = size * nmemb;

    string* response = static_cast<string*>(userdata);

    try
    {
        response->append(data, totalSize);
    }
    catch (...)
    {
        return 0;
    }

    return totalSize;
}

// Determine API endpoint
string getEndpoint(const string& type)
{
    if (type == "playing")
        return "now_playing";

    if (type == "popular")
        return "popular";

    if (type == "top")
        return "top_rated";

    if (type == "upcoming")
        return "upcoming";

    return "";
}

// Display usage instructions
void displayHelp()
{
    cout << "\nTMDB CLI - Movie Database\n\n";

    cout << "Usage:\n";
    cout << "  ./tmdb-app --type <category>\n\n";

    cout << "Available categories:\n";
    cout << "  playing     Movies currently in theatres\n";
    cout << "  popular     Popular movies\n";
    cout << "  top         Top-rated movies\n";
    cout << "  upcoming    Upcoming movies\n\n";

    cout << "Example:\n";
    cout << "  ./tmdb-app --type popular\n\n";

    cout << "Options:\n";
    cout << "  --help      Display this help menu\n\n";
}

// Fetch movie data from TMDB
int fetchMovies(const string& endpoint, string& response)
{
    const char* token = getenv("TMDB_TOKEN");

    if (token == nullptr || token[0] == '\0')
    {
        cerr << "Error: TMDB_TOKEN not found." << endl;
        return 1;
    }

    CURL* curl = curl_easy_init();

    if (curl == nullptr)
    {
        cerr << "Error: Failed to initialise curl." << endl;
        return 1;
    }

    string url = "https://api.themoviedb.org/3/movie/"
                 + endpoint;

    string auth = string("Authorization: Bearer ") + token;

    struct curl_slist* headers = nullptr;

    headers = curl_slist_append(headers, auth.c_str());

    if (headers == nullptr)
    {
        cerr << "Error: Failed to create headers." << endl;
        curl_easy_cleanup(curl);
        return 1;
    }

    response.clear();

    // Configure HTTP request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

    // Execute HTTP request
    CURLcode result = curl_easy_perform(curl);

    long httpCode = 0;

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    // Release allocated resources
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    // Handle network errors
    if (result != CURLE_OK)
    {
        cerr << "Request failed: "
             << curl_easy_strerror(result) << endl;

        return 1;
    }

    // Handle HTTP errors
    if (httpCode == 401)
    {
        cerr << "Error: Invalid API token." << endl;
        return 1;
    }

    if (httpCode == 404)
    {
        cerr << "Error: Resource not found." << endl;
        return 1;
    }

    if (httpCode == 429)
    {
        cerr << "Error: Too many requests. Try again later."
             << endl;
        return 1;
    }

    if (httpCode != 200)
    {
        cerr << "HTTP Error: " << httpCode << endl;
        return 1;
    }

    return 0;
}

// Parse JSON and display movies
int displayMovies(const string& response)
{
    try
    {
        json data = json::parse(response);

        const auto& movies = data.at("results");

        if (!movies.is_array())
        {
            cerr << "Error: Unexpected response format."
                 << endl;
            return 1;
        }

        if (movies.empty())
        {
            cout << "No movies found." << endl;
            return 0;
        }

        int count = 1;

        cout << "\n";
        cout << string(50, '=') << endl;
        cout << "                 TMDB MOVIES" << endl;
        cout << string(50, '=') << endl;

        for (const auto& movie : movies)
        {
            string title = movie.value("title", "Unknown");

            double rating = movie.value("vote_average", 0.0);

            string releaseDate = movie.value("release_date", "");

            if (releaseDate.empty())
                releaseDate = "TBA";

            cout << "\n" << count++ << ". " << title << endl;

            cout << "   Rating       : "
                 << fixed << setprecision(1)
                 << rating << "/10" << endl;

            cout << "   Release Date : "
                 << releaseDate << endl;

            cout << string(50, '-') << endl;
        }

        cout << "\nTotal movies displayed: "
             << movies.size() << "\n\n";
    }
    catch (const json::exception& e)
    {
        cerr << "JSON Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

// Main program
int main(int argc, char* argv[])
{
    if (argc == 2 && string(argv[1]) == "--help")
    {
        displayHelp();
        return 0;
    }

    if (argc != 3)
    {
        cerr << "Error: Invalid number of arguments." << endl;
        displayHelp();
        return 1;
    }

    string flag = argv[1];
    string type = argv[2];

    if (flag != "--type")
    {
        cerr << "Error: Invalid flag. Use --type." << endl;
        return 1;
    }

    string endpoint = getEndpoint(type);

    if (endpoint.empty())
    {
        cerr << "Error: Invalid movie type." << endl;
        displayHelp();
        return 1;
    }

    cout << "Fetching " << type << " movies..." << endl;

    string response;

    if (fetchMovies(endpoint, response) != 0)
    {
        return 1;
    }

    return displayMovies(response);
}