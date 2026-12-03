/*
	certh_controller.cpp

	A GUI app to remotely controll transcoder v2.7 and simulator2 tools.

	@author Petros Drakoulis
*/

//#define WINDOWS
#define MAX_CONNECTION_EFFORTS 4


#include "client_bsock_async.h"
#include "net_messenger_async.h"
#include "boost/asio.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GL/gl3w.h>
#include <GLFW/glfw3.h>
#include <string> 
#include <iostream>
#include <unistd.h> // usleep
#include "StopWatch.h"

static void glfw_error_callback(int error, const char* description)
{
    std::cout << "GLFW ERROR (" << error << "): " << description << std::endl;
}

int main(int, char**)
{
	int connection_efforts = 1; 
	std::string con_str_1;
	std::string con_str_2;
	std::string con_msg_1 = "Disconnected!";
	std::string con_msg_2 = "Disconnected!";
	
////////// NETWORKING
	boost::asio::io_context ctx;
	boost::asio::executor_work_guard<boost::asio::io_context::executor_type> wg = boost::asio::make_work_guard(ctx);
	auto config_client_1 = netcore::client_bsock_async::create(ctx);
	auto config_msger_1 = netutils::net_messenger_async::create(config_client_1);
	auto config_client_2 = netcore::client_bsock_async::create(ctx);
	auto config_msger_2 = netutils::net_messenger_async::create(config_client_2);
	
	config_client_1->on_connected().subscribe([&con_msg_1, &connection_efforts](auto _)
	{
		connection_efforts = 1;
		con_msg_1 = "Connected...";
	});

	config_client_1->on_disconnected().subscribe([&config_client_1, &con_str_1, &con_msg_1, &connection_efforts](auto _)
	{
		if(connection_efforts++ >= MAX_CONNECTION_EFFORTS)
		{
			connection_efforts = 1;
			return;
		}

		con_msg_1 = "Disconnected!";
		config_client_1->connect(con_str_1);
	});

	config_client_1->on_connection_failed().subscribe([&config_client_1, &con_str_1, &con_msg_1, &connection_efforts](auto _)
	{
		if(connection_efforts++ >= MAX_CONNECTION_EFFORTS)
		{
			connection_efforts = 1;
			return;
		}
		
		con_msg_1 = "Disconnected!";
		config_client_1->connect(con_str_1);
	});
	
	config_client_2->on_connected().subscribe([&con_msg_2, &connection_efforts](auto _)
	{
		connection_efforts = 1;
		con_msg_2 = "Connected...";
	});

	config_client_2->on_disconnected().subscribe([&config_client_2, &con_str_2, &con_msg_2, &connection_efforts](auto _)
	{
		if(connection_efforts++ >= MAX_CONNECTION_EFFORTS)
		{
			connection_efforts = 1;
			return;
		}
		
		con_msg_2 = "Disconnected!";
		config_client_2->connect(con_str_2);
	});

	config_client_2->on_connection_failed().subscribe([&config_client_2, &con_str_2, &con_msg_2, &connection_efforts](auto _)
	{
		if(connection_efforts++ >= MAX_CONNECTION_EFFORTS)
		{
			connection_efforts = 1;
			return;
		}
		
		con_msg_2 = "Disconnected!";
		config_client_2->connect(con_str_2);
	});
	
////////// GUI
	glfwSetErrorCallback(glfw_error_callback);
	if(!glfwInit())
	{
		std::cout << "glfwInit() FAILED! ABORTING...\n" << std::endl;
		return 1;
	}
	// Decide GL+GLSL versions
	const char* glsl_version = "#version 130"; // or 150
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0); // 2 for 150
    //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // for 150
	//glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // for 150 on mac
    if(!gl3wInit())
	{
		std::cout << "gl3wInit() FAILED! ABORTING...\n" << std::endl;
		return 1;
	}
	
	int w_width = 460;
	int w_height = 410;
    GLFWwindow* window = glfwCreateWindow(w_width, w_height, "CERTH All-In-One Controller", NULL, NULL);
	glfwSetWindowSizeLimits(window, w_width, w_height, w_width, w_height); // same min-max sizes to make it unresizable
	ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
	glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // enable vsync
    ImGui::CreateContext();
    ImGui::StyleColorsDark(); // dark theme
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

	int ip_1[4] = {195 , 251 , 117 , 134};
	int port_1 = 18092;
	const char* combo_1_opt[] = {"Draco"};
	int combo_1_i = 0;
	const char* combo_2_opt[] = {"Jpeg CPU" , "Jpeg GPU" , "Video GPU"};
	int combo_2_i = 0;
	const char* combo_3_opt[] = {"Very Low" , "Low" , "Mid" , "High" , "Very High"};
	int combo_3_i = 2;
	int ip_2[4] = {195 , 251 , 117 , 134};
	int port_2 = 18093;
	int fps = 11;
	
	StopWatch sw_network;
	StopWatch sw_rendering;
	
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

		ImVec2 pos_1(20, 20);
		ImGui::SetNextWindowPos(pos_1);
		ImVec2 size_1(420, 198);
		ImGui::SetNextWindowSize(size_1);
        ImGui::Begin("Transcoder v2.7 Controller", 0, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
			ImGui::InputInt4("Transcoder IP", ip_1);
			ImGui::InputInt("Configuration Port", &port_1, 0);
			if (ImGui::Button("Connect"))
			{
				con_str_1 = std::to_string(ip_1[0]) + "." + std::to_string(ip_1[1]) + "." + std::to_string(ip_1[2]) + "." + std::to_string(ip_1[3]) + ":" + std::to_string(port_1);
				config_client_1->connect(con_str_1);
			}
			ImGui::SameLine();
			ImGui::Text(con_msg_1.c_str());
			ImGui::Separator();
			ImGui::Combo("Mesh Codec", &combo_1_i, combo_1_opt, IM_ARRAYSIZE(combo_1_opt));
			ImGui::Combo("Textures Codec", &combo_2_i, combo_2_opt, IM_ARRAYSIZE(combo_2_opt));
			ImGui::Combo("Quality", &combo_3_i, combo_3_opt, IM_ARRAYSIZE(combo_3_opt));
			if (ImGui::Button("Set"))
			{
				int send_1[2] = {combo_2_i , combo_3_i};
				config_msger_1->send_data_async(send_1, sizeof(send_1));
			}
		ImGui::End();
		
		ImVec2 pos_2(20, 238);
		ImGui::SetNextWindowPos(pos_2);
		ImVec2 size_2(328, 152);
		ImGui::SetNextWindowSize(size_2);
		ImGui::Begin("Simulator2 Controller", 0, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
			ImGui::InputInt4("Simulator IP", ip_2);
			ImGui::InputInt("Control Port", &port_2, 0);
			if (ImGui::Button("Connect"))
			{
				con_str_2 = std::to_string(ip_2[0]) + "." + std::to_string(ip_2[1]) + "." + std::to_string(ip_2[2]) + "." + std::to_string(ip_2[3]) + ":" + std::to_string(port_2);
				config_client_2->connect(con_str_2);
			}
			ImGui::SameLine();
			ImGui::Text(con_msg_2.c_str());
			ImGui::Separator();
			ImGui::InputInt("Sending F.P.S.", &fps);
			if (ImGui::Button("Set"))
			{
				config_msger_2->send_data_async(&fps, sizeof(fps));
			}
		ImGui::End();
			
		if (sw_network.ElapsedMs() >= 1000 / 8) // networking. Cap network polling to 8 per second to lighten GUI.
		{
			ctx.poll();
			sw_network.Restart();
		}
		
		int64_t needs_to_sleep_more_ms = 1000 / 20 - sw_rendering.ElapsedMs(); // Cap GUI refreshes to 20 per second to lighten it.
		if (needs_to_sleep_more_ms > 0) 
			usleep(needs_to_sleep_more_ms * 1000);
		sw_rendering.Restart();
		
        ImGui::Render();
        glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwMakeContextCurrent(window);
        glfwSwapBuffers(window);
    }

	config_client_1->disconnect(); // networking
	config_client_2->disconnect(); // networking
	
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
	
    return 0;
}