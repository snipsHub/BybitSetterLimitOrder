#pragma once 
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <random>
#include <chrono>
#include <curl/curl.h>
#include <openssl/hmac.h>

// ??????? ??? ??????????? ??????? ? ????????????
inline long long getCurrentTimestampMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

// ??????? ??? ????????? ?????????? orderLinkId (???????????)
inline std::string generateOrderLinkId() {
    const std::string chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, chars.size() - 1);
    std::string result = "cpp_";
    for (int i = 0; i < 16; ++i) {
        result += chars[dis(gen)];
    }
    return result;
}

// ??????? ??? HMAC-SHA256 ???????????
inline std::string hmacSha256(const std::string& key, const std::string& data) {
    unsigned char* digest;
    digest = HMAC(EVP_sha256(), key.c_str(), key.length(),
        reinterpret_cast<const unsigned char*>(data.c_str()), data.length(), nullptr, nullptr);

    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)digest[i];
    }
    return ss.str();
}

// Callback ??? ????????? ?????? ?? libcurl
inline size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* response) {
    size_t totalSize = size * nmemb;
    response->append((char*)contents, totalSize);
    return totalSize;
}

// ???????? ??????? ??? ???????? ????????? ??????
inline static int placeLimitOrder(const std::string& apiKey, const std::string& apiSecret,
    const std::string& symbol, const std::string& side,
    const std::string& price, const std::string& qty) {

    CURL* curl;
    CURLcode res;
    std::string response;

    // ????????? ???????
    std::string category = "linear";        // spot, linear, inverse
    std::string orderType = "Limit";
    std::string timeInForce = "GTC";      // Good Till Cancel
    std::string orderLinkId = generateOrderLinkId();

    // ???????????? JSON ???? ???????
    std::string jsonBody = "{";
    jsonBody += "\"category\":\"" + category + "\",";
    jsonBody += "\"symbol\":\"" + symbol + "\",";
    jsonBody += "\"side\":\"" + side + "\",";
    jsonBody += "\"orderType\":\"" + orderType + "\",";
    jsonBody += "\"qty\":\"" + qty + "\",";
    jsonBody += "\"price\":\"" + price + "\",";
    jsonBody += "\"timeInForce\":\"" + timeInForce + "\",";
    jsonBody += "\"orderLinkId\":\"" + orderLinkId + "\"";
    jsonBody += "}";

    // ????????? ????????? ????? ? recvWindow
    long long timestamp = getCurrentTimestampMs();
    std::string recvWindow = "5000";      // 5 ?????? ???? ??????????

    // ???????????? ?????? ??? ??????? (timestamp + apiKey + recvWindow + jsonBody)
    std::string signaturePayload = std::to_string(timestamp) + apiKey + recvWindow + jsonBody;
    std::string signature = hmacSha256(apiSecret, signaturePayload);

    // ????????????? libcurl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, ("X-BAPI-API-KEY: " + apiKey).c_str());
        headers = curl_slist_append(headers, ("X-BAPI-TIMESTAMP: " + std::to_string(timestamp)).c_str());
        headers = curl_slist_append(headers, ("X-BAPI-SIGN: " + signature).c_str());
        headers = curl_slist_append(headers, ("X-BAPI-RECV-WINDOW: " + recvWindow).c_str());
        headers = curl_slist_append(headers, "X-BAPI-SIGN-TYPE: 2");  // HMAC-SHA256[reference:1]
        headers = curl_slist_append(headers, "Content-Type: application/json");

        curl_easy_setopt(curl, CURLOPT_URL, "https://api.bybit.com/v5/order/create");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonBody.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        // ?????????? ???????
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            std::cerr << "?????? curl: " << curl_easy_strerror(res) << std::endl;
        }
        else {
            std::cout << "????? ?? ?????:\n" << response << std::endl;
        }

        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
    }

    curl_global_cleanup();
    return 0;
}

