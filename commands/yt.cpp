#include "commands/yt.h"
#include <unistd.h>
#include <filesystem>
#include <sys/wait.h>
#include <oggz/oggz.h>

command_yt_play::command_yt_play(dpp::cluster& bot, config& cfg, voice* vc): bot_command(bot, cfg), vc(vc)
{
	srand(time(nullptr));
}
std::string command_yt_play::get_desc() const { return "Слушайте ютуб, нипа! Никто нам не запретит~";}

dpp::slashcommand command_yt_play::create(std::string name)
{
	dpp::slashcommand cmd = bot_command::create(name);
	cmd.add_option(dpp::command_option(dpp::co_string, "url", "Ссылка", true));
	return cmd;
}

void command_yt_play::execute(const dpp::slashcommand_t& e)
{
	if(!vc->connect(e, nullptr)){
		e.reply("Вы не в канале, мип~.");
		return;
	}


	std::string url = std::get<std::string>(e.get_parameter("url"));	
	size_t id_number = rand();
	std::string id = std::to_string(id_number);

	int stdout_pipe[2]; int stderr_pipe[2];
	if(pipe(stdout_pipe) < 0){
		e.reply("Не могу захватить stdout, мип.");
		return;
	}
	if(pipe(stderr_pipe) < 0){
		close(stdout_pipe[0]);
		close(stdout_pipe[1]);
		e.reply("Не могу захватить stderr, мип.");
		return;
	}

	int child = fork();
	if(!child){
		// child
		close(stdout_pipe[0]);
		close(stderr_pipe[0]);

		if(dup2(stdout_pipe[1], STDOUT_FILENO) == -1){
			e.reply("Не могу перенаправить stdout, мип.");
			exit(-1);
		}
		if(dup2(stderr_pipe[1], STDERR_FILENO) == -1){
			e.reply("Не могу перенаправить stderr, мип.");
			exit(-1);
		}

		int status = execl(cfg.yt_dlp_exec.c_str(), cfg.yt_dlp_exec.c_str(), "-o", id.c_str(), "-P", "./yt_downloads/", "--print", "post_process:title", "--no-playlist", "-f", "ba", "-x", "--audio-format", "opus", url.c_str(), NULL);
		close(stdout_pipe[0]);
		close(stderr_pipe[1]);
		exit(status);
	} else if(child > 0){
		close(stdout_pipe[1]);
		close(stderr_pipe[1]);

		e.reply("Пытаюсь скачать~");
		int status;
		wait(&status);
		if(status == -1)
			return;
		if(status){
			char buf[1901]; ssize_t r = read(stderr_pipe[0], buf, sizeof(buf) - 1);
			buf[r] = '\0';
			e.follow_up(std::string("Не могу скачать, мип.\n\n") + buf);
			close(stdout_pipe[0]);
			close(stderr_pipe[0]);
			return;
		}
		close(stderr_pipe[0]);

		char title[1901]; ssize_t r = read(stdout_pipe[0], title, sizeof(title) - 1);
		title[r] = '\0';
		close(stdout_pipe[0]);
		if(title[r - 1] == '\n')
			title[r - 1] = '\0';

		std::string fpath = "./yt_downloads/" + id + ".opus";
		OGGZ* track = oggz_open(fpath.c_str(), OGGZ_READ);
		if(!track){
			e.follow_up("Не могу инициализировать OGGZ, мип.");
			return;
		}

		dpp::voiceconn* v = e.from()->get_voice(e.command.guild_id);
		oggz_set_read_callback(track, -1, [](OGGZ* track, oggz_packet* pckt, long serial, void* udata){
			(void)track; (void)serial;
			dpp::voiceconn* v = reinterpret_cast<dpp::voiceconn*>(udata);
			if(v && v->voiceclient && v->voiceclient->is_ready())
				v->voiceclient->send_audio_opus(pckt->op.packet, pckt->op.bytes);
			return 0;
		}, v);

		oggz_run(track);
		e.follow_up(std::string("Загружено '") + title + "', нипа~☆");
		oggz_close(track);
		std::filesystem::remove(fpath);
	} else{
		close(stdout_pipe[0]);
		close(stdout_pipe[1]);
		close(stderr_pipe[0]);
		close(stderr_pipe[1]);
		e.reply("Не могу создать дочерний процесс, мип.");
	}
}
