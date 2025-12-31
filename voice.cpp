#include "voice.h"

void voice_object::destroy(dpp::snowflake guild_id)
{
	(void)guild_id;
}

voice::voice(dpp::cluster& bot)
{
	bot.on_voice_ready([this](const dpp::voice_ready_t& e){
		auto i = pending_on_ready.find(e.voice_client->server_id);
		if(i != pending_on_ready.end()){
			{
				std::lock_guard(i->second->mut);
				i->second->ready = true;
			}
			i->second->cv.notify_one();
			pending_on_ready.erase(e.voice_client->server_id);
		}
	});
}

bool voice::connect(const dpp::slashcommand_t& e, std::shared_ptr<voice_object> obj)
{
	dpp::guild* guild = dpp::find_guild(e.command.guild_id);
	if(!guild)
		return false;

	auto prev_obj = objects.find(e.command.guild_id);
	if(prev_obj != objects.end() && prev_obj->second)
		prev_obj->second->destroy(e.command.guild_id);
	objects[e.command.guild_id] = obj;

	dpp::voiceconn* vc = e.from()->get_voice(e.command.guild_id);
	if(!vc || !vc->voiceclient || !vc->voiceclient->is_ready()){
		std::shared_ptr<voice::lock> lock = std::make_shared<voice::lock>();
		std::unique_lock lg(lock->mut);
		pending_on_ready[e.command.guild_id] = lock;

		if(!guild->connect_member_voice(*e.owner, e.command.get_issuing_user().id)){
			pending_on_ready.erase(e.command.guild_id);
			return false;
		}

		lock->cv.wait(lg, [lock]{return lock->ready;});
	}
	else
		vc->voiceclient->stop_audio();

	return true;
}
void voice::disconnect(dpp::snowflake guild_id)
{
	auto prev_obj = objects.find(guild_id);
	if(prev_obj != objects.end() && prev_obj->second)
		prev_obj->second->destroy(guild_id);
	objects.erase(guild_id);
}
