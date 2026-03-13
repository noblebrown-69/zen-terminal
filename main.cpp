#include <ncurses.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Config {
    std::string zip = "85004";
};

Config config;
std::string weatherDisplay = "Temp: --°F  Rain: --%";  // cached

void loadConfig() {
    std::ifstream f("config.json");
    if (f.is_open()) {
        json j = json::parse(f);
        config.zip = j.value("zip", "85004");
    } else {
        std::ofstream o("config.json");
        json j = {{"zip", config.zip}};
        o << j.dump(2);
    }
}

void saveConfig() {
    std::ofstream o("config.json");
    json j = {{"zip", config.zip}};
    o << j.dump(2);
}

std::string exec(const std::string& cmd) {
    FILE* pipe = popen(cmd.c_str(), "r");
    char buffer[256];
    std::string result = "";
    while (fgets(buffer, sizeof(buffer), pipe)) result += buffer;
    pclose(pipe);
    return result;
}

std::string getZipInput() {
    std::string cmd = "zenity --entry --title='Weather' --text='Enter US zip code:' 2>/dev/null";
    return exec(cmd);
}

std::string getWeatherDisplay() {
    std::string cmd = "curl -s \"https://api.open-meteo.com/v1/forecast?latitude=33.4484&longitude=-112.0740&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=America/Phoenix&forecast_days=1\"";
    std::string raw = exec(cmd);
    try {
        json j = json::parse(raw);
        double highC = j["daily"]["temperature_2m_max"][0];
        double lowC = j["daily"]["temperature_2m_min"][0];
        int rain = j["daily"]["precipitation_probability_max"][0];
        int highF = (int)(highC * 9/5 + 32);
        int lowF = (int)(lowC * 9/5 + 32);
        return "High: " + std::to_string(highF) + "°F  Low: " + std::to_string(lowF) + "°F  Rain: " + std::to_string(rain) + "%";
    } catch (...) {
        return "Weather unavailable";
    }
}

int main() {
    loadConfig();
    weatherDisplay = getWeatherDisplay();  // initial fetch

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);     // Sakura
    init_pair(2, COLOR_CYAN, COLOR_BLACK);    // Weather

    std::vector<std::pair<int, int>> sakuras;
    srand(time(NULL));
    for (int i = 0; i < 45; ++i) {
        sakuras.emplace_back(rand() % COLS, rand() % LINES);
    }

    std::vector<std::string> quotes = {
        "\"The obstacle is the path.\" - Zen proverb",
        "\"Be water, my friend.\" - Bruce Lee",
        "\"There are no limits. There are only plateaus...\" - Bruce Lee",
        "\"Victorious warriors win first and then go to war.\" - Sun Tzu"
    };
    int quoteIndex = 0;
    int quoteTimer = 0;

    while (true) {
        erase();

        // Gentle falling sakura
        attron(COLOR_PAIR(1));
        for (auto &s : sakuras) {
            mvprintw(s.second, s.first, "*");
            if (rand() % 4 == 0) s.second++;
            if (s.second >= LINES) s.second = 0;
        }
        attroff(COLOR_PAIR(1));

        // Weather box (real data)
        attron(COLOR_PAIR(2));
        mvprintw(1, 2, "WEATHER");
        mvprintw(2, 4, "Zip: %s", config.zip.c_str());
        mvprintw(3, 4, "%s", weatherDisplay.c_str());
        attroff(COLOR_PAIR(2));

        // Quotes (readable, 8-second cycle)
        quoteTimer++;
        if (quoteTimer > 160) {
            quoteIndex = (quoteIndex + 1) % quotes.size();
            quoteTimer = 0;
        }
        mvprintw(LINES/2, 2, "%s", quotes[quoteIndex].c_str());

        // Clock
        time_t now = time(nullptr);
        mvprintw(LINES - 2, 2, "%s", ctime(&now));

        // Instruction
        mvprintw(LINES - 1, 2, "Press W for zip • Q to quit");

        refresh();

        int ch = getch();
        if (ch == 'q' || ch == 'Q') break;
        if (ch == 'w' || ch == 'W') {
            std::string input = getZipInput();
            if (!input.empty()) {
                config.zip = input;
                saveConfig();
                weatherDisplay = getWeatherDisplay();  // refresh only when changed
            }
        }

        usleep(50000);  // smooth 20 fps
    }

    endwin();
    return 0;
}
