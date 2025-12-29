#include "command.h"

bot_command::bot_command(dpp::cluster& bot, config& cfg): bot(bot), cfg(cfg){}
dpp::slashcommand bot_command::create(dpp::cluster& bot, std::string name)
{
	return dpp::slashcommand(name, get_desc(), bot.me.id);
}
