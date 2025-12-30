#include "commands/stop.h"

command_stop::command_stop(dpp::cluster& bot, config& cfg, voice* vc): bot_command(bot, cfg), vc(vc) {}
std::string command_stop::get_desc() const { return "Вам надоело слушать, нипа~?"; }

void command_stop::execute(const dpp::slashcommand_t& e)
{
	vc->disconnect(e.command.guild_id);
	e.from()->disconnect_voice(e.command.guild_id);
	e.reply("Отключаюсь~");
}
