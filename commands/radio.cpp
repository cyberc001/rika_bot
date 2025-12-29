#include "commands/radio.h"

command_radio::command_radio(dpp::cluster& bot, config& cfg): bot_command(bot, cfg),
						g_thread(command_radio::g_thread_func, std::ref(*this))
{
	g_loop = g_main_loop_new(NULL, 0);
}
void command_radio::g_thread_func(command_radio& inst)
{
	g_main_loop_run(inst.g_loop);
}

std::string command_radio::get_desc() const { return "nippah"; }
dpp::slashcommand command_radio::create(dpp::cluster& bot, std::string name)
{
	dpp::slashcommand cmd = bot_command::create(bot, name);
	dpp::command_option opt_station(dpp::co_string, "station", "Station name", true);
	for(auto i = cfg.stations.begin(); i != cfg.stations.end(); ++i)
		opt_station.add_choice(dpp::command_option_choice(i->first, i->first));
	cmd.add_option(opt_station);
	return cmd;
}

void command_radio::execute(const dpp::slashcommand_t& e)
{
	dpp::guild* guild = dpp::find_guild(e.command.guild_id);
	auto st_info = cfg.stations.find(std::get<std::string>(e.get_parameter("station")));
	if(st_info == cfg.stations.end()){
		e.reply("Не знаю такой станции, мип.");
		return;
	}
	if(!guild->connect_member_voice(*e.owner, e.command.get_issuing_user().id))
		e.reply("Вы не в голосовом канале, нипа~...");
	else {
		auto station = stations.find(st_info->first);
		if(station == stations.end()){
			// initialize station
			std::shared_ptr<command_radio::station> st = std::make_shared<command_radio::station>();
			std::string err = st->init(this, st_info->first, st_info->second);
			if(err.size()){
				e.reply("Ошибка создания станции, мип.\n" + err);
				return;
			}
			stations[st_info->first] = st;
			station = stations.find(st_info->first);
		}
		// stop receiving a different station
		auto prev_station = global_receivers.find(e.command.guild_id);
		if(prev_station != global_receivers.end() && prev_station->second != station->second){
			prev_station->second->receivers.erase(e.command.guild_id);
			if(!prev_station->second->receivers.size()){
				prev_station->second->destroy();
				stations.erase(prev_station->second->name);
			}
		}

		station->second->receivers[e.command.guild_id] = e.from()->shard_id;
		global_receivers[e.command.guild_id] = station->second;

		e.reply("Слушаю " + st_info->first + ", нипа~!");
	}
}


GstFlowReturn _station_new_sample(GstElement* sink, command_radio::station* st)
{
	GstSample* sample;
	g_signal_emit_by_name(sink, "pull-sample", &sample);
	if(sample){
		GstBuffer* buf = gst_sample_get_buffer(sample);
		if(buf){
			void* data; gsize data_size;
			gst_buffer_extract_dup(buf, 0, 48000, &data, &data_size);

			for(auto i = st->receivers.begin(); i != st->receivers.end(); ++i){
				dpp::discord_client* shard = st->parent->bot.get_shard(i->second);
				dpp::voiceconn* vc = shard->get_voice(i->first);
				if(vc && vc->voiceclient && vc->voiceclient->is_ready())
					vc->voiceclient->send_audio_opus(reinterpret_cast<const uint8_t*>(data), data_size, buf->duration / 1000000);
			}
			g_free(data);
		} 
		gst_sample_unref(sample);
		return GST_FLOW_OK;
	}
	return GST_FLOW_FLUSHING;
}
std::string command_radio::station::init(command_radio* _parent, std::string _name, std::string uri)
{
	parent = _parent;
	name = _name;

	GstPad *pad, *ghost_pad;
	std::string err = "";

	pipeline = gst_parse_launch(("playbin uri=" + uri).c_str(), NULL);
	if(!pipeline){
		err = "Cannot initialize playbin pipeline";
		goto end;
	}

	opus_enc = gst_element_factory_make("opusenc", NULL);
	if(!opus_enc){
		err = "Cannot initialize opus_enc module";
		goto end;
	}

	app_sink = gst_element_factory_make("appsink", NULL);
	if(!app_sink){
		err = "Cannot initialize application sink";
		goto end;
	}
	g_object_set(app_sink, "emit-signals", TRUE, NULL);
	g_signal_connect(app_sink, "new-sample", G_CALLBACK(_station_new_sample), this);

	sink_bin = gst_bin_new(NULL);
	if(!sink_bin){
		err = "Cannot create a bin";
		goto end;
	}
	gst_bin_add_many(GST_BIN(sink_bin), opus_enc, app_sink, NULL);
	gst_element_link_many(opus_enc, app_sink, NULL);
	pad = gst_element_get_static_pad(opus_enc, "sink");
	ghost_pad = gst_ghost_pad_new("sink", pad);
	gst_pad_set_active(ghost_pad, 1);
	gst_element_add_pad(sink_bin, ghost_pad);
	gst_object_unref(pad);

	g_object_set(GST_OBJECT(pipeline), "audio-sink", sink_bin, NULL);
	if(gst_element_set_state(pipeline, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE){
		err = "Cannot change state to playing";
		goto end;
	}

	return "";

end:
	if(pipeline) gst_object_unref(pipeline);
	if(sink_bin) gst_object_unref(sink_bin);
	if(opus_enc) gst_object_unref(opus_enc);
	if(app_sink) gst_object_unref(app_sink);
	return err;
}

void command_radio::station::destroy()
{
	gst_element_set_state (pipeline, GST_STATE_NULL);
	if(pipeline) gst_object_unref(pipeline);
}
