#include <dpp/dpp.h>
#include <unordered_map>
#include "config.h"
#include "commands/radio.h"

#include <iostream>

int main(int argc, char** args)
{
	gst_init(&argc, &args);

	config cfg("config.json");
	dpp::cluster bot(cfg.token);

	voice* vc = new voice();

	radio* cmd_radio = new radio(bot, cfg, vc);
	std::unordered_map<std::string, bot_command*> commands = {
		{"radio_play", new command_radio_play(bot, cfg, cmd_radio)},
		{"radio_stop", new command_radio_stop(bot, cfg, cmd_radio)}
	};

	bot.on_ready([&bot, &commands](const dpp::ready_t& e){
		if(dpp::run_once<struct bot_init>()){
			//bot.global_bulk_command_delete();
			for(auto i = commands.begin(); i != commands.end(); ++i)
				bot.global_command_create(i->second->create(i->first));
		}
	});
	bot.on_slashcommand([&bot, &commands](const dpp::slashcommand_t& e){
		auto cmd = commands.find(e.command.get_command_name());
		if(cmd == commands.end())
			std::cerr << "Unknown command " << e.command.get_command_name() << std::endl;
		else
			cmd->second->execute(e);
	});


	bot.start(dpp::st_wait);
	return 0;
}
