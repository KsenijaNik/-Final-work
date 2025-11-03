#include "ConverterJSON.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <nlohmann/json.hpp>
#include <iomanip>

using json = nlohmann::json;

static const std::string CONFIG_FILE = "config.json";
static const std::string REQUESTS_FILE = "requests.json";
static const std::string ANSWERS_FILE = "answers.json";

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    std::ifstream in(CONFIG_FILE);
    if (!in.is_open()) {
        throw std::runtime_error("config file is missing");
    }
    json j;
    in >> j;
    if (!j.contains("config")) {
        throw std::runtime_error("config file is empty");
    }
    if (!j["config"].contains("version") || j["config"]["version"].get<std::string>() != "0.1") {
        throw std::runtime_error("config.json has incorrect file version");
    }
    std::vector<std::string> result;
    if (j.contains("files") && j["files"].is_array()) {
        for (auto &p : j["files"]) {
            std::ifstream f(p.get<std::string>());
            if (!f.is_open()) {
                std::cerr << "warning: file not found: " << p.get<std::string>() << std::endl;
                result.push_back("");
                continue;
            }
            std::stringstream ss;
            ss << f.rdbuf();
            result.push_back(ss.str());
        }
    }
    return result;
}

int ConverterJSON::GetResponsesLimit() {
    std::ifstream in(CONFIG_FILE);
    if (!in.is_open()) throw std::runtime_error("config file is missing");
    json j; in >> j;
    if (!j.contains("config")) throw std::runtime_error("config file is empty");
    if (!j["config"].contains("version") || j["config"]["version"].get<std::string>() != "0.1") {
        throw std::runtime_error("config.json has incorrect file version");
    }
    if (j["config"].contains("max_responses")) return j["config"]["max_responses"].get<int>();
    return 5;
}

std::vector<std::string> ConverterJSON::GetRequests() {
    std::ifstream in(REQUESTS_FILE);
    if (!in.is_open()) {
        return {};
    }
    json j; in >> j;
    std::vector<std::string> res;
    if (j.contains("requests") && j["requests"].is_array()) {
        for (auto &r : j["requests"]) res.push_back(r.get<std::string>());
    }
    return res;
}

void ConverterJSON::putAnswers(std::vector<std::vector<std::pair<int, float>>> answers) {
    json out;
    out["answers"] = json::object();
    int limit = GetResponsesLimit();
    for (size_t i = 0; i < answers.size(); ++i) {
        std::stringstream id;
        id << "request" << std::setw(3) << std::setfill('0') << (i+1);
        json item;
        if (answers[i].empty()) {
            item["result"] = "false";
        } else {
            item["result"] = "true";
            json relevance = json::array();
            int taken = 0;
            for (auto &p : answers[i]) {
                if (taken >= limit) break;
                json entry;
                entry["docid"] = p.first;
                entry["rank"] = p.second;
                relevance.push_back(entry);
                ++taken;
            }
            item["relevance"] = relevance;
        }
        out["answers"][id.str()] = item;
    }
    std::ofstream ofs(ANSWERS_FILE);
    ofs << out.dump(4);
}