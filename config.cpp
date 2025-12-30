#include "config.h"
#include <fstream>
#include <nlohmann/json.hpp>

#include <iostream>

std::string get_string(nlohmann::json& data, std::string key, bool optional = false)
{
	if(!data[key].is_string()){
		if(optional)
			return "";
		throw new std::runtime_error("Key '" + key + "' is not a string");
	}
	return data[key].get<std::string>();
}
nlohmann::json get_json_array(nlohmann::json& data, std::string key)
{
	if(!data[key].is_array())
		throw new std::runtime_error("Key '" + key + "' is not an array");
	return data[key];
}

config::config(std::string fpath)
{
	std::ifstream fd(fpath);
	if(!fd)
		throw new std::runtime_error("Cannot open file for reading");
	nlohmann::json data = nlohmann::json::parse(fd);

	token = get_string(data, "token");

	nlohmann::json json_stations = get_json_array(data, "stations");	
	for(nlohmann::json::iterator i = json_stations.begin(); i != json_stations.end(); ++i){
		nlohmann::json& station = *i;
		std::string name = get_string(station, "name");
		std::string url = get_string(station, "url");
		stations[name] = url;
	}

	yt_dlp_exec = get_string(data, "yt_dlp_exec", true);
}
