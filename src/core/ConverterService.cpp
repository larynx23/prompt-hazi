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

static json tomlNodeToJson(const toml::node& n) {
    using namespace toml;
    if (n.is_table()) {
        json obj = json::object();
        for (auto& [k, v] : *n.as_table()) obj[k] = tomlNodeToJson(*v);
        return obj;
    }
    if (n.is_array()) {
        json arr = json::array();
        for (auto& v : *n.as_array()) arr.push_back(tomlNodeToJson(*v));
        return arr;
    }
    if (n.is_value()) {
        const auto& v = *n.as_value();
        switch (v.storage()) {
            case value_t::NULL_: return nullptr;
            case value_t::BOOLEAN: return v.as<boolean>();
            case value_t::INT64: return v.as<int64_t>();
            case value_t::FLOAT: return v.as<double>();
            case value_t::STRING: return v.as<std::string>();
            case value_t::LOCAL_DATE:
            case value_t::LOCAL_TIME:
            case value_t::LOCAL_DATE_TIME:
            case value_t::OFFSET_DATE_TIME:
                return v.to_string();
            default: return v.to_string();
        }
    }
    return nullptr;
}

static toml::value jsonToTomlValue(const json& j) {
    using namespace toml;
    if (j.is_null()) return value{toml::value_t::NULL_};
    if (j.is_boolean()) return value{j.get<bool>()};
    if (j.is_number_integer()) return value{j.get<int64_t>()};
    if (j.is_number_float()) return value{j.get<double>()};
    if (j.is_string()) return value{j.get<std::string>()};
    if (j.is_array()) {
        array arr;
        for (const auto& el : j) arr.push_back(jsonToTomlValue(el));
        return arr;
    }
    if (j.is_object()) {
        table t;
        for (auto it = j.begin(); it != j.end(); ++it) t.insert_or_assign(it.key(), jsonToTomlValue(it.value()));
        return t;
    }
    return value{};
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
            auto tbl = toml::parse(input);
            intermediate = tomlNodeToJson(*tbl);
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
            toml::value v = jsonToTomlValue(intermediate);
            std::ostringstream ss;
            ss << v;
            return ss.str();
        }
    } catch (const std::exception& ex) {
        throw std::runtime_error(std::string("Conversion error: ") + ex.what());
    }
    throw std::runtime_error("Conversion error: unknown");
}

} // namespace core

