/*
	simulator.cpp

	A live transcoder testing tool.

	@author Alexandros Doumanoglou
	@author Petros Drakoulis
 
	Usage: ./Transcoding_simulator -i <transcoder_ip> -c <transcoder_config_message_port> -s <transcoder_data_input_port> -r <transcoder_data_output_port> -f <pay_file_path> -n <frames_to_send> -t <experiment_timeout> -g <use_gpu>

	-i (required): Transcoder's IP
	-c (optional): Transcoder's configuration message port (default = 18092)
	-s (optional): Transcoder's data input port (default = 18091) - simulator sends data to this port
	-r (optional): Transcoder's data output port (default = 18090) - simulator receives data from this port
	-f (required): Local path of a pay file
	-n (optional): Number of frames to send. Pay files usually have 500 frames, so n should be <= 500 (default = 50)
	-t (optional): Experiment timeout. If the experiment has not been completed in t seconds it fails (default = 60)
	-g (optional): Use GPU/CUDA acceleration. Yes: 1 , No: 0 (default = 0)

	Example: ./Transcoding_simulator -i 195.251.117.116 -c 18092 -s 18091 -r 18090 -f ./path/to/_SpaceWars_Player1_Reconstruction_0.pay -n 50 -t 60 -g 1

	Example: ./Transcoding_simulator -i 195.251.117.116 -f ./path/to/_SpaceWars_Player1_Reconstruction_0.pay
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

using namespace netcore;
using namespace netutils;
using namespace net::utils;

std::vector<std::vector<char>> read_pay_file(const std::string& fpath,bool& success)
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

	for (int i = 0; i < nframes; i++) {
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
	std::string trans_ip;
	std::string config_port;
	std::string trans_in_port;
	std::string trans_out_port;
	std::string fpath;
	std::string fcount;
	std::string timeout;
	std::string gpu;

	CLI::App app{ "Usage: ./Transcoding_simulator -i <transcoder_ip> -c <transcoder_config_message_port> -s <transcoder_data_input_port> -r <transcoder_data_output_port> -f <pay_file_path> -n <frames_to_send> -t <experiment_timeout>" };
	app.add_option("-i", trans_ip, "Transcoder's IP")->required();
	app.add_option("-c", config_port, "Transcoder's configuration message port (default = 18092)")->set_default_val("18092");
	app.add_option("-s", trans_in_port, "Transcoder's data input port (default = 18091) - simulator sends data to this port")->set_default_val("18091");
	app.add_option("-r", trans_out_port, "Transcoder's data output port (default = 18090) - simulator receives data from this port")->set_default_val("18090");
	app.add_option("-f", fpath, "Local path of a pay file")->required();
	app.add_option("-n", fcount, "Number of frames to send. Pay files usually have 500 frames, so n should be <= 500 (default = 50)")->set_default_val("50");
	app.add_option("-t", timeout, "Experiment timeout. If the experiment has not been completed in t seconds it fails (default = 60)")->set_default_val("60");
	app.add_option("-g", gpu, "Use GPU/CUDA acceleration. Yes: 1 , No: 0 (default = 0)")->set_default_val("0");
	CLI11_PARSE(app, argc, argv);

	static plog::ColorConsoleAppender<plog::MessageOnlyFormatter> consoleAppender;
	plog::init(plog::debug, &consoleAppender);
	LOGF << "\nTRANSCODING SIMULATION START";

	bool out_result = false;
	bool in_result = false;
	bool fopen_success = true;

	double interv = boost::lexical_cast<double>(timeout);
	int frame_count = boost::lexical_cast<int>(fcount);
	uint32_t GPU_flag = boost::lexical_cast<int>(gpu);

	std::chrono::nanoseconds exp_duration = std::chrono::nanoseconds((int64_t)interv * 1000000000);

	auto data = read_pay_file(fpath, fopen_success);

	if (!fopen_success)
	{
		LOGW << "ERROR OPENING PAY FILE";
		LOGF << "SIMULATION FAILED";
		return 1;
	}

	int current_pos = 0;
	auto total_frames = std::min(data.size(),(size_t)frame_count);

	boost::asio::io_context ctx;

	bool finish = false;

	auto config_client = client_bsock_async::create(ctx);
	auto out_client = client_bsock_async::create(ctx);
	auto in_client = client_bsock_async::create(ctx);
	auto out_timer = periodic_timer::create(ctx);
	auto experiment_timer = periodic_timer::create(ctx);
	experiment_timer->set_timer_interval(exp_duration);

	experiment_timer->on_tick().subscribe([&finish](auto _) {
		finish = true;
	});

	auto config_msger = net_messenger_async::create(config_client);


	config_client->on_connected().subscribe([&config_client, &config_msger, &GPU_flag](auto _) {
		LOGI << "CONFIG MESSAGE CONNECTION ESTABLISHED";

		// draco-high , authority_mask , GPU_flag
		uint32_t config_message[] = { 32 , UINT_MAX, GPU_flag };

		config_msger->send_data_async(config_message, sizeof(config_message));
		LOGF << "CONFIGURATION MESSAGE SENT";
	});

	config_client->on_disconnected().subscribe([](auto _) {
		LOGI << "CONFIG MESSAGE CONNECTION CLOSED";
	});

	config_client->on_connection_failed().subscribe([&finish](auto _) {
		LOGW << "CONFIG MESSAGE CONNECTION FAILED";
		finish = true;
	});


	out_client->on_connected().subscribe([&out_timer](auto _) {
		LOGI << "OUTGOING CONNECTION ESTABLISHED";
		out_timer->start_async();
	});

	out_client->on_disconnected().subscribe([&out_timer](auto _) {
		LOGI << "OUTGOING CONNECTION CLOSED";
		out_timer->stop_async();
	});

	out_client->on_connection_failed().subscribe([&finish](auto _) {
		LOGW << "OUTGOING CONNECTION FAILED";
		finish = true;
	});


	in_client->on_connected().subscribe([](auto _) {
		LOGI << "INGOING CONNECTION ESTABLISHED";
	});

	in_client->on_disconnected().subscribe([](auto _) {
		LOGI << "INGOING CONNECTION CLOSED";
	});

	in_client->on_connection_failed().subscribe([&finish](auto _) {
		LOGW << "INGOING CONNECTION FAILED";
		finish = true;
	});


	out_timer->set_timer_interval(std::chrono::nanoseconds(66 * 1000 * 1000));

	auto out_msger = net_messenger_async::create(out_client);
	auto in_msger = net_messenger_async::create(in_client);

	size_t total_frames_received = 0;

	in_msger->on_msg_received().subscribe([&total_frames_received, total_frames, &in_result](auto data) {
		total_frames_received++;
		LOGW << "RECEIVED FRAME: " << total_frames_received << "\t" << static_cast<int>(data->size() / 1024.0) << " KB";
		if (total_frames == total_frames_received) {
			in_result = true;
		}
	});

	StopWatch sw;
	int count = 0;

	size_t total_frames_sent = 0;

	out_timer->on_tick().subscribe([&out_timer,&out_client, &in_client,&config_client,&current_pos, &data, &out_msger, &sw, &count, total_frames, &out_result,&total_frames_sent](auto _) {

		if (!out_client->is_connected() || !in_client->is_connected() || !config_client->is_connected())
			return;

		if (total_frames_sent >= total_frames)
		{
			out_timer->stop_async();
			return;
		}

		count++;
		total_frames_sent++;
		LOGE << "STREAMED FRAME: " << total_frames_sent << "\t" << static_cast<int>(data[current_pos].size() / 1024.0) << " KB";
		out_msger->send_data_async(data[current_pos].data(), data[current_pos].size());
		current_pos = (current_pos + 1) % data.size();

		if (sw.ElapsedMs() > 1000) {
			LOGD << "FPS: " << count;
			count = 0;
			sw.Restart();
		}

		if (total_frames_sent >= total_frames) {
			out_result = true;
			out_timer->stop_async();
		}
	}); // end of lamda.

	try
	{
		config_client->connect(trans_ip + ":" + config_port);
		in_client->connect(trans_ip + ":" + trans_out_port);
		out_client->connect(trans_ip + ":" + trans_in_port);
	}
	catch (std::exception& ex)
	{
		LOGW << "FATAL ERROR WHILE TRYING TO CONNECT TO END POINT. WRONG IP/PORT ?";
		return 1;
	}

	experiment_timer->start_async();

	while (!finish && !(in_result && out_result)) {
		ctx.poll();
	}

	while (in_client->is_connected() || out_client->is_connected()) {
		in_client->disconnect();
		out_client->disconnect();
		config_client->disconnect();
		ctx.poll();
	}

	bool success = out_result && in_result;

	LOGF <<  (success ? "SIMULATION SUCCESS" : "SIMULATION FAILED");

	return success ? 0 : 1;
}