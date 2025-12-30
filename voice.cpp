#include "voice.h"

void voice_object::destroy(dpp::snowflake guild_id) {}

bool voice::connect(const dpp::slashcommand_t& e, std::shared_ptr<voice_object> obj)
{
	dpp::guild* guild = dpp::find_guild(e.command.guild_id);
	if(!guild)
		return false;
	if(!guild->connect_member_voice(*e.owner, e.command.get_issuing_user().id))
		return false;

	auto prev_obj = objects.find(e.command.guild_id);
	if(prev_obj != objects.end())
		prev_obj->second->destroy(e.command.guild_id);
	objects[e.command.guild_id] = obj;

	return true;
}
void voice::disconnect(dpp::snowflake guild_id)
{
	auto prev_obj = objects.find(guild_id);
	if(prev_obj != objects.end())
		prev_obj->second->destroy(guild_id);
	objects.erase(guild_id);
}
