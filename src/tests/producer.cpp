/**
	producer.cpp

	A .pay file kafka producer-looper.

	@author Petros Drakoulis
*/

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <StopWatch.h>
#include <networking_kafka_producer.h>

#define GUI_UPDATE_MS 1000
#define PRINT_FRAME_SIZES
//#define WAIT_AT_THE_END_OF_FILE
//#define TRANSPLANT_OUTER_TIMESTAMP_TO_INNER
//#define MAKE_NEW_TIMESTAMP

int main(int argc, char* argv[])
{
	std::string broker_ip_port = argv[1];
	std::string topic = argv[2];
	double target_fps = std::atof(argv[3]); // Implicitly capped at 1000 fps because of clocks' ms resolution.
	int replication_factor = std::atoi(argv[4]);
	std::string payfile_path = argv[5];
	
	networking_kafka_producer obj(broker_ip_port, topic);
	
	StopWatch timer1;
	StopWatch timer2;
	uint64_t counter = 0;
	uint64_t counter_at_last_gui_update = 0;
	int32_t nFrames;
	int32_t frame = 0;
	long long new_timestamp_ms = 0;
	
	std::ifstream inputstream(payfile_path, std::ios::in | std::ios::binary);
	inputstream.read((char*)(&nFrames), sizeof(nFrames));

	for (;;)
	{
		counter++;
		frame = frame == nFrames ? 1 : frame + 1;
		if (frame == 1)
		{
			#ifdef WAIT_AT_THE_END_OF_FILE
				std::cout << "File begin. Pres ENTER to start streaming!" << std::endl;
				getchar();
			#endif
			inputstream.seekg(sizeof(nFrames), std::ios::beg); // Stin arxi to payfile exei to nFrames
		}
		
		int32_t framesize;
		long long out_timestamp;
		inputstream.read((char*)(&framesize), sizeof(framesize));
		//inputstream.read((char*)(&out_timestamp), sizeof(out_timestamp));
		//std::vector<char> framebuffer(framesize - sizeof(out_timestamp));
		std::vector<char> framebuffer(framesize);
		inputstream.read(framebuffer.data(), framebuffer.size());
		//#ifdef TRANSPLANT_OUTER_TIMESTAMP_TO_INNER
		//	memcpy(framebuffer.data(), &out_timestamp, sizeof(out_timestamp));
		//#endif
		while (timer2.ElapsedMs() < 1000 / target_fps){/*wait*/}
		//#ifdef MAKE_NEW_TIMESTAMP
		//	new_timestamp_ms += timer2.ElapsedMs()-1; // -1 is found to compensate quite accuratelly for hidden delays of sending opperation.
		//	memcpy(framebuffer.data(), &new_timestamp_ms, sizeof(new_timestamp_ms));
		//#endif
		obj.send(framebuffer, framebuffer.size());
		#ifdef PRINT_FRAME_SIZES
			std::cout << framebuffer.size() << " bytes sent" << std::endl;
		#endif
		timer2.Restart();
		
		if (timer1.ElapsedMs() >= GUI_UPDATE_MS)
		{
			std::cout << "Producing at " << (counter - counter_at_last_gui_update) / (0.001 * timer1.ElapsedMs()) << " fps" << std::endl;
			counter_at_last_gui_update = counter;
			timer1.Restart();
		}
	}
	
	return 0;
}
