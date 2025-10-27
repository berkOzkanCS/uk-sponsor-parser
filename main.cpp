#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <sqlite3.h>

void showProgress(size_t current, size_t total) {
    int barWidth = 50;
    float progress = (float)current / total;
    int pos = barWidth * progress;
    std::cout << "\r[";
    for (int i = 0; i < barWidth; ++i)
        std::cout << (i < pos ? "=" : (i == pos ? ">" : " "));
    std::cout << "] " << int(progress * 100.0) << "%";
    std::cout.flush();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./out [CSV file name].\n";
        return 1;
    }

    sqlite3* db;
    sqlite3_open("data.db", &db);

    std::string filename = argv[1];
    std::ifstream fs(filename);
    std::string line;

    // Count total lines
    size_t total = 0;
    while (std::getline(fs, line)) ++total;
    fs.clear();
    fs.seekg(0);

    std::vector<std::string> headers;
    bool tableCreated = false;
    size_t count = 0;

    while (std::getline(fs, line)) {
        ++count;
        std::stringstream ss(line);
        std::string cell;
        std::vector<std::string> row;

        while (std::getline(ss, cell, ',')) row.push_back(cell);

        if (!tableCreated) {
            headers = row;
            std::string sql = "CREATE TABLE IF NOT EXISTS data (";
            for (size_t i = 0; i < headers.size(); ++i) {
                sql += headers[i] + " TEXT";
                if (i < headers.size() - 1) sql += ", ";
            }
            sql += ");";
            sqlite3_exec(db, sql.c_str(), 0, 0, 0);
            tableCreated = true;
            continue;
        }

        std::string sql = "INSERT INTO data VALUES(";
        for (size_t i = 0; i < row.size(); ++i) {
            sql += "'" + row[i] + "'";
            if (i < row.size() - 1) sql += ", ";
        }
        sql += ");";
        sqlite3_exec(db, sql.c_str(), 0, 0, 0);

        if (count % 50 == 0 || count == total) // update occasionally
            showProgress(count, total);
    }

    std::cout << "\nDone.\n";
    sqlite3_close(db);
    return 0;
}
