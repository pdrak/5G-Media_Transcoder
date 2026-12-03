    ***********************************    
    ****** Transcoding Simulator ******
    ***********************************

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
