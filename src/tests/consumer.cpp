/**
	consumer.cpp

	A kafka consumer and payfile recorder.

	@author Petros Drakoulis
*/

#include "networking_kafka_consumer.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include <ostream> // usleep
#include "StopWatch.h"

#define PRINT_PAYLOAD
#define PRINT_FIRST_X_CHARACTERS 400
#define CAP_REFRESH_RATE_HZ 25
//#define SAVE_TO_PAYFILE
//#define PAYFILE_PATH "/media/drak/Data/Drakoulis/Local/MyTemps/testdata/1_profile_6.pay"
//#define PAYFILE_FRAME_COUNT 500

int main(int argc, char* argv[])
{
	std::string brokerip_port = argv[1];
	std::string topic_partition = argv[2];
	
	std::cout << "brokerip_port: " << brokerip_port << "\ntopic_partition: " << topic_partition << "\n" << std::endl;
	
	networking_kafka_consumer obj(brokerip_port, topic_partition);
	std::vector<char> buffer;
	StopWatch sw;
#ifdef SAVE_TO_PAYFILE
	int count = 0;
	int32_t frame_count = PAYFILE_FRAME_COUNT;
	std::ofstream payfile;
	payfile.open(PAYFILE_PATH, std::ios::out | std::ios::binary | std::ios::trunc); // is set to override old file if exists.
	payfile.write((const char*)(&frame_count), sizeof(int32_t));
#endif
	
	for(;;)
	{
		if(obj.poll_receive(buffer))
		{
			std::cout << "              " << buffer.size() << " Bytes Received!              \n";
#ifdef PRINT_PAYLOAD
			std::cout << "-------------------------------------------------\n";
			for (int i = 0; i < buffer.size() && i < PRINT_FIRST_X_CHARACTERS; i++)
				std::cout << buffer[i];
			std::cout << "\n-------------------------------------------------\n";		
#endif
			std::cout << std::endl;
			
#ifdef SAVE_TO_PAYFILE
			if (count++ == frame_count) // close file.
			{
				payfile.close();
				std::cout << "Done with writting!" << std::endl;
				break; // exit after writting the file.
			}
			else if (payfile.good()) // write frame.
			{
				int32_t frame_size = buffer.size();
				payfile.write((const char*)(&frame_size), sizeof(int32_t));
				payfile.write((const char*)(buffer.data()), frame_size);
			}
#endif			
		}
		
		int64_t needs_to_sleep_more_ms = 1000 / CAP_REFRESH_RATE_HZ - sw.ElapsedMs();
		if (needs_to_sleep_more_ms > 0) 
			usleep(needs_to_sleep_more_ms * 1000);
		sw.Restart();
	}
	
	return 0;
}