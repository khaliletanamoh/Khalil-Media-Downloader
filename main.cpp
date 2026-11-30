#include <iostream>
#include <string>
#include <filesystem>
#include <cstdlib>
#include <limits>
#include <sys/wait.h>

using namespace std;
namespace fs = std::filesystem;

class MediaDownloader {
private:
    const string downloadFolder = "downloads";

    string shellQuote(const string& value) const {
        string result = "'";

        for (char c : value) {
            if (c == '\'')
                result += "'\\''";
            else
                result += c;
        }

        result += "'";
        return result;
    }

    bool isValidURL(const string& url) const {
        return url.rfind("https://", 0) == 0 ||
               url.rfind("http://", 0) == 0;
    }

    bool checkDownloader() const {
        return system(
            "python -m yt_dlp --version >/dev/null 2>&1"
        ) == 0;
    }

    void prepareFolder() const {
        fs::create_directories(downloadFolder);
    }

    void download(const string& url, bool audio) {
        if (!isValidURL(url)) {
            cout << "\nError: Invalid URL!\n";
            return;
        }

        prepareFolder();

        string command =
            "python -m yt_dlp --no-playlist --progress ";

        if (audio) {
            command += "--extract-audio ";
            command += "--audio-format mp3 ";
            command += "--audio-quality 0 ";
        } else {
            command += "-f \"bv*+ba/b\" ";
            command += "--merge-output-format mp4 ";
        }

        string output =
            downloadFolder + "/%(title).200B.%(ext)s";

        command += "-o " + shellQuote(output) + " ";
        command += "-- " + shellQuote(url);

        cout << "\n====================================\n";
        cout << "       DOWNLOAD STARTED\n";
        cout << "====================================\n";

        int status = system(command.c_str());

        if (status != -1 &&
            WIFEXITED(status) &&
            WEXITSTATUS(status) == 0) {

            cout << "\nDownload completed successfully!\n";
            cout << "Saved in: " << downloadFolder << "/\n";

        } else {
            cout << "\nDownload failed!\n";
            cout << "Check your internet connection and URL.\n";
        }
    }

    string getURL() const {
        string url;

        cout << "\nPaste media URL: ";
        getline(cin, url);

        return url;
    }

public:
    void start() {
        if (!checkDownloader()) {
            cout << "Error: yt-dlp is not installed.\n";
            return;
        }

        prepareFolder();

        int choice;

        do {
            cout << "\n";
            cout << "====================================\n";
            cout << "       KHALIL MEDIA DOWNLOADER\n";
            cout << "====================================\n";
            cout << "  1. Download Video\n";
            cout << "  2. Download Audio (MP3)\n";
            cout << "  3. Exit\n";
            cout << "====================================\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "\nInvalid input! Enter a number.\n";

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                continue;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            switch (choice) {
                case 1:
                    download(getURL(), false);
                    break;

                case 2:
                    download(getURL(), true);
                    break;

                case 3:
                    cout << "\nThank you for using "
                         << "Khalil Media Downloader!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Select 1-3.\n";
            }

        } while (choice != 3);
    }
};

int main() {
    MediaDownloader app;
    app.start();

    return 0;
}
