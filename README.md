# TMDB CLI

A command-line application built with C++17 that fetches
real-time movie information from The Movie Database (TMDB)
API and displays it directly in the terminal.

## Features

- Browse popular movies
- Discover top-rated movies
- View upcoming releases
- Explore movies currently in theatres
- Display movie titles, ratings and release dates
- Handle network failures and invalid API responses
- Authenticate using environment variables

## Tech Stack

| Technology | Purpose |
|------------|---------|
| C++17 | Core application |
| libcurl | HTTP requests |
| nlohmann/json | JSON parsing |
| TMDB API | Movie information |
| Makefile | Build automation |

## Installation

### Prerequisites

- C++17 compatible compiler
- libcurl
- nlohmann/json
- Make
- Homebrew (for the included macOS build configuration)

### Install dependencies on macOS

Install Apple's Command Line Tools if needed.

```bash
xcode-select --install
```

Install the JSON library.

```bash
brew install nlohmann-json
```

### API Configuration

1. Create an account at https://www.themoviedb.org/
2. Navigate to Settings > API.
3. Obtain your API Read Access Token.
4. Store it in an environment variable.

For Bash:

```bash
read -rs -p "Enter TMDB token: " TMDB_TOKEN
export TMDB_TOKEN
```

The token must be configured in each new terminal session.

### Build

```bash
make
```

## Usage

```bash
./tmdb-app --type <category>
```

| Command | Description |
|---------|-------------|
| `./tmdb-app --type popular` | Popular movies |
| `./tmdb-app --type top` | Top-rated movies |
| `./tmdb-app --type playing` | Now playing movies |
| `./tmdb-app --type upcoming` | Upcoming movies |
| `./tmdb-app --help` | Display help menu |

## Example Output

```text
Fetching top movies...

==================================================
                 TMDB MOVIES
==================================================

1. The Shawshank Redemption
   Rating       : 8.7/10
   Release Date : 1994-09-23
--------------------------------------------------

2. The Godfather
   Rating       : 8.7/10
   Release Date : 1972-03-14
--------------------------------------------------
```

## Project Structure

- `main.cpp` — Application source code
- `Makefile` — Build configuration
- `.gitignore` — Git exclusion rules
- `README.md` — Project documentation

## Error Handling

The application handles:

- Invalid command-line arguments
- Missing or invalid API credentials
- Network connection failures
- HTTP errors
- Request timeouts
- JSON parsing exceptions
- Empty movie lists

## Concepts Applied

- Command-line argument parsing
- REST API integration
- HTTP requests and authentication
- JSON parsing
- Callback functions
- Pointers and references
- Exception handling
- Modular programming
- Build automation

## Future Improvements

- Movie search by title
- Genre-based filtering
- Pagination support
- Coloured terminal output
- Local response caching
- Cross-platform build support

## Credits

Built as part of the roadmap.sh backend projects.

https://roadmap.sh/projects/tmdb-cli

This product uses the TMDB API but is not endorsed
or certified by TMDB.

## Author

Harshvardhan Singh Rawat