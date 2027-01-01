#pragma once
#include <algorithm>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

struct HighscoreEntry
{
    int score = 0;
    std::string levelLabel;
    std::string date;
};

class HighscoreManager
{
public:
    static constexpr size_t MAX_ENTRIES = 8;

    static std::string todayDate()
    {
        std::time_t now = std::time(nullptr);
        std::tm localTm{};
#ifdef _WIN32
        localtime_s(&localTm, &now);
#else
        localtime_r(&now, &localTm);
#endif
        char buf[16]{};
        std::strftime(buf, sizeof(buf), "%Y-%m-%d", &localTm);
        return std::string(buf);
    }

    static std::vector<HighscoreEntry> load(const std::string& path = "highscores.dat")
    {
        std::vector<HighscoreEntry> entries;
        std::ifstream in(path);
        if (!in.is_open())
            return entries;

        std::string line;
        while (std::getline(in, line))
        {
            if (line.empty())
                continue;

            std::stringstream ss(line);
            std::string scoreStr, label, date;
            if (!std::getline(ss, scoreStr, '|'))
                continue;
            std::getline(ss, label, '|');
            std::getline(ss, date, '|');

            try
            {
                int val = std::stoi(scoreStr);
                if (val <= 0)
                    continue;
                HighscoreEntry e;
                e.score = val;
                e.levelLabel = label.empty() ? "Day (Lv 1)" : label;
                e.date = date;
                entries.push_back(e);
            }
            catch (...)
            {
                continue;
            }
        }

        sortAndTrim(entries);
        return entries;
    }

    static void save(std::vector<HighscoreEntry> entries, const std::string& path = "highscores.dat")
    {
        sortAndTrim(entries);
        std::ofstream out(path, std::ios::trunc);
        if (!out.is_open())
            return;

        for (const auto& e : entries)
        {
            out << e.score << '|' << e.levelLabel << '|' << e.date << '\n';
        }
    }

    static bool recordScore(int score, const std::string& levelLabel, const std::string& path = "highscores.dat")
    {
        if (score <= 0)
            return false;

        std::vector<HighscoreEntry> entries = load(path);
        HighscoreEntry incoming;
        incoming.score = score;
        incoming.levelLabel = levelLabel;
        incoming.date = todayDate();

        entries.push_back(incoming);
        sortAndTrim(entries);
        save(entries, path);

        for (const auto& e : entries)
        {
            if (e.score == incoming.score && e.levelLabel == incoming.levelLabel && e.date == incoming.date)
                return true;
        }
        return false;
    }

private:
    static void sortAndTrim(std::vector<HighscoreEntry>& entries)
    {
        std::stable_sort(entries.begin(), entries.end(),
            [](const HighscoreEntry& a, const HighscoreEntry& b)
            {
                return a.score > b.score;
            });

        if (entries.size() > MAX_ENTRIES)
            entries.resize(MAX_ENTRIES);
    }
};
