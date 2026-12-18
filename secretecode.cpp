#include <iostream>
#include <string>
#include <curl/curl.h>

using namespace std;

size_t WriteCallback(void* contents, size_t size,
    size_t nmemb, void* userp) {

    size_t total = size * nmemb;

    string* output = static_cast<string*>(userp);

    output->append(static_cast<char*>(contents), total);

    return total;
}

string getDocument(string url) {

    CURL* curl = curl_easy_init();
    string html;

    if (curl) {

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &html);

        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        CURLcode result = curl_easy_perform(curl);

        if (result != CURLE_OK) {
            cout << "Download failed: "
                 << curl_easy_strerror(result) << endl;

            html = "";
        }

        curl_easy_cleanup(curl);
    }

    return html;
}