#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <dpp/dpp.h>

#include "config.h"

class bot_command
{
public:
	bot_command(dpp::cluster&, config&);

	virtual dpp::slashcommand create(dpp::cluster& bot, std::string name);
	virtual std::string get_desc() const = 0;

	virtual void execute(const dpp::slashcommand_t&) = 0;

	dpp::cluster& bot;
	config& cfg;
};

#endif
