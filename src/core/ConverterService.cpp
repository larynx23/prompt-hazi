#include "core/ConverterService.h"

#include <nlohmann/json.hpp>
#include <yaml-cpp/yaml.h>
#include <toml++/toml.h>

using json = nlohmann::json;

namespace core {

static json yamlNodeToJson(const YAML::Node& node) {
    if (!node) return nullptr;
    if (node.IsScalar()) {
        const std::string s = node.Scalar();
        if (s == "null" || s == "~") return nullptr;
        if (s == "true") return true;
        if (s == "false") return false;
        try {
            if (s.find('.') != std::string::npos) return std::stod(s);
            return std::stoll(s);
        } catch (...) {
            return s;
        }
    }
    if (node.IsSequence()) {
        json arr = json::array();
        for (const auto& it : node) arr.push_back(yamlNodeToJson(it));
        return arr;
    }
    if (node.IsMap()) {
        json obj = json::object();
        for (const auto& kv : node) {
            obj[kv.first.as<std::string>()] = yamlNodeToJson(kv.second);
        }
        return obj;
    }
    return nullptr;
}

static YAML::Node jsonToYamlNode(const json& j) {
    if (j.is_null()) return YAML::Node();
    if (j.is_boolean()) return YAML::Node(j.get<bool>());
    if (j.is_number_integer()) return YAML::Node(j.get<long long>());
    if (j.is_number_float()) return YAML::Node(j.get<double>());
    if (j.is_string()) return YAML::Node(j.get<std::string>());
    if (j.is_array()) {
        YAML::Node seq(YAML::NodeType::Sequence);
        for (const auto& el : j) seq.push_back(jsonToYamlNode(el));
        return seq;
    }
    if (j.is_object()) {
        YAML::Node map(YAML::NodeType::Map);
        for (auto it = j.begin(); it != j.end(); ++it) map[it.key()] = jsonToYamlNode(it.value());
        return map;
    }
    return YAML::Node();
}

// Convert toml node views to JSON using toml++ v3 API
static json tomlNodeToJson(const toml::node_view<const toml::node>& n) {
    if (!n) return nullptr;
    if (n.is_table()) {
        json obj = json::object();
        if (auto tbl = n.as_table()) {
            for (auto& kv : *tbl) obj[std::string(kv.first)] = tomlNodeToJson(toml::node_view<const toml::node>{ &kv.second });
        }
        return obj;
    }
    if (n.is_array()) {
        json arr = json::array();
        if (auto a = n.as_array()) {
            for (auto& el : *a) arr.push_back(tomlNodeToJson(toml::node_view<const toml::node>{ &el }));
        }
        return arr;
    }
    if (n.is_value()) {
        if (auto b = n.value<bool>()) return *b;
        if (auto i = n.value<int64_t>()) return *i;
        if (auto d = n.value<double>()) return *d;
        if (auto s = n.value<std::string>()) return *s;
        // fallback: stream the node representation
        std::ostringstream oss;
        oss << n;
        return oss.str();
    }
    return nullptr;
}

static json tomlNodeToJson(const toml::node& n) {
    return tomlNodeToJson(toml::node_view<const toml::node>{ &n });
}

// Convert JSON to toml::table/array using toml++ v3 API
static toml::array jsonToTomlArray(const json& j);
static toml::table jsonToTomlTable(const json& j);

static toml::array jsonToTomlArray(const json& j) {
    toml::array a;
    for (const auto& el : j) {
        if (el.is_null()) a.push_back(std::string("null"));
        else if (el.is_boolean()) a.push_back(el.get<bool>());
        else if (el.is_number_integer()) a.push_back(el.get<int64_t>());
        else if (el.is_number_float()) a.push_back(el.get<double>());
        else if (el.is_string()) a.push_back(el.get<std::string>());
        else if (el.is_array()) a.push_back(jsonToTomlArray(el));
        else if (el.is_object()) a.push_back(jsonToTomlTable(el));
    }
    return a;
}

static toml::table jsonToTomlTable(const json& j) {
    toml::table t;
    for (auto it = j.begin(); it != j.end(); ++it) {
        const auto& key = it.key();
        const auto& val = it.value();
        if (val.is_null()) t.insert_or_assign(key, std::string("null"));
        else if (val.is_boolean()) t.insert_or_assign(key, val.get<bool>());
        else if (val.is_number_integer()) t.insert_or_assign(key, val.get<int64_t>());
        else if (val.is_number_float()) t.insert_or_assign(key, val.get<double>());
        else if (val.is_string()) t.insert_or_assign(key, val.get<std::string>());
        else if (val.is_array()) t.insert_or_assign(key, jsonToTomlArray(val));
        else if (val.is_object()) t.insert_or_assign(key, jsonToTomlTable(val));
    }
    return t;
}

std::string ConverterService::convert(const std::string& input, FormatType from, FormatType to) const {
    try {
        json intermediate;

        // parse input to intermediate JSON
        if (from == FormatType::Json) {
            intermediate = json::parse(input);
        } else if (from == FormatType::Yaml) {
            YAML::Node n = YAML::Load(input);
            intermediate = yamlNodeToJson(n);
        } else if (from == FormatType::Toml) {
            toml::table tbl = toml::parse(input);
            intermediate = tomlNodeToJson(toml::node_view<const toml::node>{ &tbl });
        }

        // serialize intermediate to target
        if (to == FormatType::Json) {
            return intermediate.dump(2);
        } else if (to == FormatType::Yaml) {
            YAML::Node out = jsonToYamlNode(intermediate);
            YAML::Emitter emitter;
            emitter << out;
            return std::string(emitter.c_str());
        } else if (to == FormatType::Toml) {
            // TOML spec: root must be a table, not an array
            // If intermediate is an array, wrap it in a table
            if (intermediate.is_array()) {
                toml::table t;
                t.insert_or_assign("data", jsonToTomlArray(intermediate));
                std::ostringstream ss;
                ss << t;
                return ss.str();
            } else if (intermediate.is_object()) {
                toml::table t = jsonToTomlTable(intermediate);
                std::ostringstream ss;
                ss << t;
                return ss.str();
            } else {
                // Scalar value: wrap in a table with a single key
                toml::table t;
                if (intermediate.is_null()) t.insert_or_assign("value", std::string("null"));
                else if (intermediate.is_boolean()) t.insert_or_assign("value", intermediate.get<bool>());
                else if (intermediate.is_number_integer()) t.insert_or_assign("value", intermediate.get<int64_t>());
                else if (intermediate.is_number_float()) t.insert_or_assign("value", intermediate.get<double>());
                else if (intermediate.is_string()) t.insert_or_assign("value", intermediate.get<std::string>());
                std::ostringstream ss;
                ss << t;
                return ss.str();
            }
        }
    } catch (const std::exception& ex) {
        throw std::runtime_error(std::string("Conversion error: ") + ex.what());
    }
    throw std::runtime_error("Conversion error: unknown");
}

} // namespace core

