#ifndef COMMANDS_RADIO_H
#define COMMANDS_RADIO_H

#include "command.h"
#include <unordered_map>
#include <thread>
#include <gst/gst.h>

class radio
{
	friend class command_radio_play;
	friend class command_radio_stop;
public:
	radio(dpp::cluster&, config&);
	
	struct station
	{
		std::string init(radio* parent, std::string name, std::string uri);
		void destroy();

		std::string name;

		radio* parent;
		GstElement *pipeline = nullptr,
			   *sink_bin = nullptr,
			   *opus_enc = nullptr, *app_sink = nullptr;

		uint8_t buffer[11520];
		size_t buffer_pos = 0;
		std::unordered_map<dpp::snowflake, uint32_t> receivers; // guild_id -> shard_id
	};

	GMainLoop* g_loop;

	dpp::cluster& bot;
	config& cfg;

private:

	std::unordered_map<std::string, std::shared_ptr<station>> stations;
	std::unordered_map<dpp::snowflake, std::shared_ptr<station>> global_receivers; // guild_id -> station

	std::thread g_thread;
	static void g_thread_func(radio& inst);
};

// Subcommands

class command_radio_play : public bot_command
{
public:
	command_radio_play(dpp::cluster&, config&, radio*);

	virtual dpp::slashcommand create(std::string name);
	virtual std::string get_desc() const;

	virtual void execute(const dpp::slashcommand_t&);
private:
	radio* parent;
};

class command_radio_stop : public bot_command
{
public:
	command_radio_stop(dpp::cluster&, config&, radio*);

	virtual std::string get_desc() const;

	virtual void execute(const dpp::slashcommand_t&);
private:
	radio* parent;

};

#endif
