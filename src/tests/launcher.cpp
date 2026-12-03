/**
	launcher.cpp

	Transcoder's execution starting point. It automatically selects the appropriate CPU/GPU version of the transcoder executable.

	@author Petros Drakoulis
*/

#include <iostream>
#include <string>
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

// Used for replacing " with \"
std::string ReplaceString(std::string subject, const std::string& search, const std::string& replace)
{
    size_t pos = 0;
	
    while ((pos = subject.find(search, pos)) != std::string::npos)
	{
         subject.replace(pos, search.length(), replace);
         pos += replace.length();
    }
	
    return subject;
}

int main(int argc, char* argv[])
{
	int e;
	
	if (argc == 2)
	{
		rapidjson::Document d;
		d.Parse(argv[1]);
		if (!d.IsObject())
			goto abort;
		
		std::string callstring = "export LD_LIBRARY_PATH=../../executables;../../executables/";
		
		if (
			d.HasMember("gpu_node")
		)
		{
			int gpu_node = std::stoi(d["gpu_node"].GetString());
			
			switch (gpu_node)
			{
			case 0:
				callstring += "transcoder_cpu \"" + ReplaceString(std::string(argv[1]), std::string("\""), std::string("\\\"")) + "\"";
				std::cout << "COMMAND TO BE EXECUTED: '$ " << callstring << "'\n" << std::endl;
				e = std::system(callstring.c_str());
				break;
			case 1:
				callstring += "transcoder_gpu \"" + ReplaceString(std::string(argv[1]), std::string("\""), std::string("\\\"")) + "\"";
				std::cout << "COMMAND TO BE EXECUTED: '$ " << callstring << "'\n" << std::endl;
				e = std::system(callstring.c_str());
				break;
			default:
				std::cout << "ILLEGAL INPUT VALUE! \"gpu_node\" MUST BE IN [0: CPU-only node , 1: GPU-enabled node].\n";
				goto abort;
			}
		}
		else
		{
			std::cout << "NO \"gpu_node\" OPTION FOUND! FALLBACK TO DEFAULT SETTINGS...\n" << std::endl;
			
			callstring += "transcoder_cpu \"" + ReplaceString(std::string(argv[1]), std::string("\""), std::string("\\\"")) + "\"";
			std::cout << "COMMAND TO BE EXECUTED: '$ " << callstring << "'\n" << std::endl;
			e = std::system(callstring.c_str());
		}
	}
	else
	abort: {
		std::cout << "BAD INPUT ARGUMENTS!" << std::endl;
		
		return 1; // Fail, exit!
	}
	
	return 0;
}