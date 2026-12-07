#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#include "AppController.h"
#include "ConsoleUI.h"
#include "LibraryService.h"

using namespace std;

namespace {

const string DATA_FOLDER_NAME = "data";

/// Kiem tra thu muc co chua file Admin.txt hay khong.
bool hasAdminFile(const string& directory) {
    ifstream file((directory + "/" + ADMIN_FILE_NAME).c_str());
    return file.is_open();
}

/// Tim thu muc data/ khi chay tu thu muc goc, tu build/ hoac tu x64/Debug (Visual Studio).
string resolveDataDirectory(const string& executablePath) {
    vector<string> candidates = {DATA_FOLDER_NAME, "../" + DATA_FOLDER_NAME,
                                 "../../" + DATA_FOLDER_NAME};

    const size_t lastSlash = executablePath.find_last_of("/\\");
    if (lastSlash != string::npos) {
        const string executableDirectory = executablePath.substr(0, lastSlash);
        candidates.push_back(executableDirectory + "/" + DATA_FOLDER_NAME);
        candidates.push_back(executableDirectory + "/../" + DATA_FOLDER_NAME);
        candidates.push_back(executableDirectory + "/../../" + DATA_FOLDER_NAME);
    }

    for (const string& candidate : candidates) {
        if (hasAdminFile(candidate)) {
            return candidate;
        }
    }
    return "";
}

}  // namespace

int main(int argc, char* argv[]) {
    ConsoleUI ui;
    const string executablePath = argc > 0 ? argv[0] : "";
    const string dataDirectory = resolveDataDirectory(executablePath);
    if (dataDirectory.empty()) {
        ui.printTitleBox("LOI KHOI DONG");
        ui.printError("Khong tim thay thu muc data/ chua file Admin.txt.");
        ui.printHint("Hay chay chuong trinh tu thu muc goc cua project hoac thu muc build/.");
        ui.waitForKey();
        return EXIT_FAILURE;
    }

    LibraryService service(dataDirectory);
    const ServiceResult loadResult = service.loadAll();
    if (!loadResult.isSuccess()) {
        ui.printTitleBox("LOI KHOI DONG");
        ui.printError(loadResult.getMessage());
        ui.waitForKey();
        return EXIT_FAILURE;
    }

    AppController app(service, ui);
    return app.run(loadResult.getMessage());
}
