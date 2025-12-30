#ifndef VOICE_H
#define VOICE_H

#include <dpp/dpp.h>
#include <unordered_map>

struct voice_object
{
	virtual void destroy(dpp::snowflake guild_id);
};

class voice
{
public:
	bool connect(const dpp::slashcommand_t& e, std::shared_ptr<voice_object> obj);
	void disconnect(dpp::snowflake guild_id);
private:
	std::unordered_map<dpp::snowflake, std::shared_ptr<voice_object>> objects;
};

#endif
