#ifndef COMMANDS_YT_H
#define COMMANDS_YT_H

#include "command.h"
#include "voice.h"

class command_yt_play : public bot_command
{
public:
	command_yt_play(dpp::cluster&, config&, voice*);
	virtual dpp::slashcommand create(std::string name);

	virtual void execute(const dpp::slashcommand_t&);
	virtual std::string get_desc() const;
private:
	voice* vc;
};

#endif
