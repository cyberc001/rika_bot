#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <unordered_map>

class config
{
public:
	config(std::string fpath);

	std::string token;

	std::unordered_map<std::string, std::string> stations;
	std::string yt_dlp_exec;
};

#endif
