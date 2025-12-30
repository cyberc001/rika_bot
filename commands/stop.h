#ifndef COMMANDS_STOP_H
#define COMMANDS_STOP_H

#include "command.h"
#include "voice.h"

class command_stop : public bot_command
{
public:
	command_stop(dpp::cluster&, config&, voice*);
	
	virtual void execute(const dpp::slashcommand_t&);
	virtual std::string get_desc() const;
private:
	voice* vc;
};

#endif
