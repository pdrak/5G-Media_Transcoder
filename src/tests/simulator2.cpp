/*
	simulator2.cpp

	A live transcoder testing tool.

	@author Alexandros Doumanoglou
	@author Petros Drakoulis
	@args

	-a (required): Autonomous mode Off-On. Off: 0 , On: 1. If autonomous is On, it sends a configuration message to the transcoder upon connection. Else, -c -q -x options are being ignored and the controller tool GUI should be used instead to parametrize the transcoder
	-i (required): Transcoder's IP
	-c (optional): Transcoder's configuration message port (default = 18092)
	-s (optional): Transcoder's data input port (default = 18091) - simulator sends data to this port
	-r (optional): Transcoder's data output port (default = 18090) - simulator receives data from this port
	-b (optional): Simulator's hidden port 1 (default = random)
	-y (optional): Simulator's hidden port 2 (default = random)
	-o (optional): Simulator's hidden port 3 (default = random)
	-f (required): Local path of a pay file
	-n (optional): Number of frames to send (default = 50)
	-t (optional): Experiment timeout. If the experiment has not been completed in t seconds it fails (default = 60)
	-q (optional): Transcoding quality. Very Low: 0 , Low: 1 , Mid: 2 , High: 3 , Very High: 4 (default = 2)
	-p (optional): Sending fps (default = 11)
	-x (optional): Textures Codec. Jpeg CPU: 0 , Jpeg GPU: 1 , Video GPU: 2 (default = 0)

	Example: ./simulator2 -a 1 -i 195.251.117.116 -c 18092 -s 18091 -r 18090 -f ./path/to/_SpaceWars_Player1_Reconstruction_1.pay -n 100 -t 120 -q 4 -p 15 -x 2
	Example: ./simulator2 -a 1 -i 195.251.117.116 -f ./path/to/_SpaceWars_Player1_Reconstruction_1.pay
*/

#include <iostream>
#include "client_bsock_async.h"
#include "net_messenger_async.h"
#include "periodic_timer.h"
#include "boost/asio.hpp"
#include "boost/lexical_cast.hpp"
#include <fstream>
#include <vector>
#include "StopWatch.h"
#include <algorithm>
#include "cli/CLI11.hpp"
#include "plog/Log.h"
#include "plog/Appenders/ColorConsoleAppender.h"
#include "plog/Formatters/MessageOnlyFormatter.h"
#include "plog/Appenders/RollingFileAppender.h"
#include "trans_net_mod.h"

using namespace netcore;
using namespace netutils;

std::vector<std::vector<char>> read_pay_file(const std::string& fpath, bool& success)
{
	std::vector<std::vector<char>> data;
	std::ifstream f(fpath.c_str(), std::ifstream::binary);

	if (!f.is_open())
	{
		success = false;
		return data;
	}

	int32_t nframes;
	f.read(reinterpret_cast<char*>(&nframes), sizeof(int32_t));
	LOGD << "Number of frames in pay file: " << nframes;

	for (int i = 0; i < nframes; i++)
	{
		int32_t framesize;
		f.read(reinterpret_cast<char*>(&framesize), sizeof(framesize));
		std::vector<char> framedata;
		framedata.resize(framesize);
		f.read(framedata.data(), framesize);
		data.push_back(std::move(framedata));
	}

	f.close();
	return data;
}

int main(int argc, char** argv)
{
	std::string aut_mode;
	std::string trans_ip;
	std::string config_port;
	std::string trans_in_port;
	std::string trans_out_port;
	std::string hidden_port_1;
	std::string hidden_port_2;
	std::string hidden_port_3;
	std::string fpath;
	std::string fcount;
	std::string timeout;
	std::string qual;
	std::string fps;
	std::string t_codec;

	srand(time(NULL));
	
	CLI::App app{ "Usage: ./Transcoding_simulator -i <transcoder_ip> -c <transcoder_config_message_port> -s <transcoder_data_input_port> -r <transcoder_data_output_port> -f <pay_file_path> -n <frames_to_send> -t <experiment_timeout>" };
	app.add_option("-a", aut_mode, "Autonomous mode Off-On. Off: 0 , On: 1. If autonomous On, it sends a configuration message to transcoder upon connection. Else, configuration options are being ignored and the controller tool should be used instead to parametrize the transcoder")->required();
	app.add_option("-i", trans_ip, "Transcoder's IP")->required();
	app.add_option("-c", config_port, "Transcoder's configuration message port (default = 18092)")->set_default_val("18092");
	app.add_option("-s", trans_in_port, "Transcoder's data input port (default = 18091) - simulator sends data to this port")->set_default_val("18091");
	app.add_option("-r", trans_out_port, "Transcoder's data output port (default = 18090) - simulator receives data from this port")->set_default_val("18090");
	app.add_option("-b", hidden_port_1, "Simulator's hidden port 1 (default = random)")->set_default_val(std::to_string(rand() % 1000 + 10000)); // between [10.000 , 10.999]
	app.add_option("-y", hidden_port_2, "Simulator's hidden port 2 (default = random)")->set_default_val(std::to_string(rand() % 1000 + 10000));
	app.add_option("-o", hidden_port_3, "Simulator's hidden port 3 (default = random)")->set_default_val(std::to_string(rand() % 1000 + 10000));
	app.add_option("-f", fpath, "Local path of a pay file")->required();
	app.add_option("-n", fcount, "Number of frames to send. Pay files usually have 500 frames, so n should be <= 500 (default = 50)")->set_default_val("50");
	app.add_option("-t", timeout, "Experiment timeout. If the experiment has not been completed in t seconds it fails (default = 60)")->set_default_val("60");
	app.add_option("-q", qual, "Transcoding quality. Very Low: 0 , Low: 1 , Mid: 2 , High: 3 , Very High: 4 (default = 2)")->set_default_val("2");
	app.add_option("-p", fps, "Sending fps (default = 11)")->set_default_val("11");
	app.add_option("-x", t_codec, "Textures Codec. Jpeg CPU: 0 , Jpeg GPU: 1 , Video GPU: 2 (default = 0)")->set_default_val("0");
	CLI11_PARSE(app, argc, argv);

	bool autonomous_mode = boost::lexical_cast<bool>(aut_mode);
	double interv = boost::lexical_cast<double>(timeout);
	std::chrono::nanoseconds exp_duration = std::chrono::nanoseconds((int64_t)interv * 1000000000);
	int frame_count = boost::lexical_cast<int>(fcount);
	int framesPerSec = boost::lexical_cast<int>(fps);
	int quality = boost::lexical_cast<uint32_t>(qual);
	int tex_codec = boost::lexical_cast<uint32_t>(t_codec);

	static plog::ColorConsoleAppender<plog::MessageOnlyFormatter> consoleAppender;
	plog::init(plog::debug, &consoleAppender);
	LOGF << "\nTRANSCODING SIMULATION START";

	bool fopen_success = true;
	auto data = read_pay_file(fpath, fopen_success);
	if (!fopen_success)
	{
		LOGW << "ERROR OPENING PAY FILE";
		LOGF << "SIMULATION FAILED";
		return 1;
	}

	StopWatch sw;
	StopWatch sw2;
	StopWatch sw3; // Must never be reset for the RTTs to be valid !
	int current_pos = 0;
	auto total_frames = frame_count;
	bool finish = false;

	boost::asio::io_context ctx;
	boost::asio::executor_work_guard<boost::asio::io_context::executor_type> wg = boost::asio::make_work_guard(ctx);
	trans_net::trans_net_mod netmod(std::atoi(hidden_port_1.c_str()), std::atoi(hidden_port_2.c_str()), std::atoi(hidden_port_3.c_str()));
	auto config_client = client_bsock_async::create(ctx);
	auto out_client = client_bsock_async::create(ctx);
	auto in_client = client_bsock_async::create(ctx);
	auto config_msger = net_messenger_async::create(config_client);
	auto out_msger = net_messenger_async::create(out_client);
	auto in_msger = net_messenger_async::create(in_client);
	auto out_timer = net::utils::periodic_timer::create(ctx);
	auto experiment_timer = net::utils::periodic_timer::create(ctx);
	
	experiment_timer->set_timer_interval(exp_duration);
	out_timer->set_timer_interval(std::chrono::nanoseconds(static_cast<int64_t>(1.0/framesPerSec * 1000000000)));
	
	experiment_timer->on_tick().subscribe([&finish](auto _)
	{
		finish = true; // experiment timeout
	});
	
	netmod.on_config_received().subscribe
	([
		&framesPerSec,
		&out_timer
	](auto data)
	{
		std::memcpy(&framesPerSec, data->data(), sizeof(framesPerSec));
		out_timer->set_timer_interval(std::chrono::nanoseconds(static_cast<int64_t>(1.0/framesPerSec * 1000000000)));
	});
	
	config_client->on_connected().subscribe([&config_client, &config_msger, &quality, &tex_codec, &sw2](auto _)
	{
		LOGI << "CONFIG MESSAGE CONNECTION ESTABLISHED (" << std::round(sw2.ElapsedUs() / 1000.0) << " ms to connect)";

		int config_message[2] = {tex_codec , quality};

		config_msger->send_data_async(config_message, sizeof(config_message));
		LOGE << "CONFIGURATION MESSAGE SENT";
	});

	config_client->on_disconnected().subscribe([&finish, &sw2, &config_client, &trans_ip, &config_port](auto _)
	{
		LOGI << "CONFIG MESSAGE CONNECTION CLOSED";
		
		if (!finish)
		{
			LOGI << "TRYING TO RECONNECT...";
			sw2.Restart();
			config_client->connect(trans_ip + ":" + config_port);
		}
	});

	config_client->on_connection_failed().subscribe([&finish, &sw2, &config_client, &trans_ip, &config_port](auto _)
	{
		LOGW << "CONFIG MESSAGE CONNECTION FAILED";

		if (!finish)
		{
			LOGI << "TRYING TO RECONNECT...";
			sw2.Restart();
			config_client->connect(trans_ip + ":" + config_port);
		}
	});

	out_client->on_connected().subscribe([&out_timer, &sw2](auto _)
	{
		LOGI << "OUTGOING CONNECTION ESTABLISHED (" << std::round(sw2.ElapsedUs() / 1000.0) << " ms to connect)";
		out_timer->start_async();
	});

	out_client->on_disconnected().subscribe([&out_timer, &finish, &sw2, &out_client, &trans_ip, &trans_in_port](auto _)
	{
		LOGI << "OUTGOING CONNECTION CLOSED";
		out_timer->stop_async();

		if (!finish)
		{
			LOGI << "TRYING TO RECONNECT...";
			sw2.Restart();
			out_client->connect(trans_ip + ":" + trans_in_port);
		}
	});

	out_client->on_connection_failed().subscribe([&finish, &sw2, &out_client, &trans_ip, &trans_in_port](auto _)
	{
		LOGW << "OUTGOING CONNECTION FAILED";

		if (!finish)
		{
			LOGI << "TRYING TO RECONNECT...";
			sw2.Restart();
			out_client->connect(trans_ip + ":" + trans_in_port);
		}
	});

	in_client->on_connected().subscribe([&sw2](auto _)
	{
		LOGI << "INGOING CONNECTION ESTABLISHED (" << std::round(sw2.ElapsedUs() / 1000.0) << " ms to connect)";
	});

	in_client->on_disconnected().subscribe([&finish, &sw2, &in_client, &trans_ip, &trans_out_port](auto _)
	{
		LOGI << "INGOING CONNECTION CLOSED";

		if (!finish)
		{
			LOGI << "TRYING TO RECONNECT...";
			sw2.Restart();
			in_client->connect(trans_ip + ":" + trans_out_port);
		}
	});

	in_client->on_connection_failed().subscribe([&finish, &sw2, &in_client, &trans_ip, &trans_out_port](auto _)
	{
		LOGW << "INGOING CONNECTION FAILED";

		if (!finish)
		{
			LOGI << "TRYING TO RECONNECT...";
			sw2.Restart();
			in_client->connect(trans_ip + ":" + trans_out_port);
		}
	});

	size_t total_frames_received = 0;

	in_msger->on_msg_received().subscribe([&total_frames_received, total_frames, &finish, &sw3](auto data)
	{
		total_frames_received++;
		uint64_t now = sw3.ElapsedUs();
		uint64_t trans_proc_time; // external timestamp
		uint64_t received_timestamp; // internal timestamp
		std::memcpy(&trans_proc_time, data->data(), sizeof(trans_proc_time));
		std::memcpy(&received_timestamp, data->data() + sizeof(trans_proc_time), sizeof(received_timestamp));

		LOGW << "RECEIVED FRAME: " << total_frames_received << " <-- " << static_cast<int>(data->size() / 1024.0) << " KB , " << std::round((now - received_timestamp) / 1000.0) << " ms RTT (" << std::round(trans_proc_time / 1000.0) << " ms transcoding)";

		if (total_frames_received == total_frames)
		{
			finish = true;
		}
	});

	int count = 0;
	uint64_t count_size = 0;
	size_t total_frames_sent = 0;

	out_timer->on_tick().subscribe([&out_timer, &out_client, &in_client, &current_pos, &data, &out_msger, &sw, &count, &total_frames,&total_frames_sent, &sw3, &count_size](auto _)
	{
		if (!out_client->is_connected() || !in_client->is_connected())
			return;

		if (total_frames_sent == total_frames)
		{
			return;
		}
		
		total_frames_sent++;
		count++;

		// Timetamp message (internal timestamp)
		uint64_t timestamp = sw3.ElapsedUs();
		std::memcpy(data[current_pos].data() + sizeof(uint64_t), &timestamp, sizeof(timestamp));

		// Send message
		out_msger->send_data_async(data[current_pos].data(), data[current_pos].size());
		count_size += data[current_pos].size();
		
		LOGE << "STREAMED FRAME: " << total_frames_sent << " --> " << static_cast<int>(data[current_pos].size() / 1024.0) << " KB";
		current_pos = (current_pos + 1) % data.size();

		if (sw.ElapsedMs() > 1000)
		{
			LOGD << "FPS: " << count << " (" << std::round(count_size * 8.0 / 1000000) << " Mbps)";
			count = 0;
			count_size = 0;
			sw.Restart();
		}
	});

	try
	{
		sw2.Restart();
		if (autonomous_mode)
			config_client->connect(trans_ip + ":" + config_port);

		sw2.Restart();
		in_client->connect(trans_ip + ":" + trans_out_port);

		sw2.Restart();
		out_client->connect(trans_ip + ":" + trans_in_port);
	}
	catch (std::exception& ex)
	{
		LOGW << "FATAL ERROR WHILE TRYING TO CONNECT TO END POINT. WRONG IP:PORT ?";
		return 1;
	}

	experiment_timer->start_async();
	netmod.start_async();

	while (!finish)
	{
		ctx.poll();
		netmod.process(); // non-blocking
	}
	
	while (in_client->is_connected() || out_client->is_connected() || config_client->is_connected())
	{
		in_client->disconnect();
		out_client->disconnect();
		config_client->disconnect();
		ctx.poll();
	}

	experiment_timer->stop_async();
	out_timer->stop_async();
	netmod.stop_async();

	LOGF <<  (total_frames == total_frames_received ? "SIMULATION SUCCESS !!!" : (total_frames - total_frames_received) + " FRAMES LOST! SIMULATION FAILED");

	return 0;
}