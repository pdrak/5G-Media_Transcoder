# CMake generated Testfile for 
# Source directory: /home/drak/Git/Transcoder/deps/librdkafka-master/tests
# Build directory: /home/drak/Git/Transcoder/nb/Librdkafka/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(RdKafkaTestInParallel "/home/drak/Git/Transcoder/nb/Librdkafka/tests/rdkafka_test" "-p5")
add_test(RdKafkaTestSequentially "/home/drak/Git/Transcoder/nb/Librdkafka/tests/rdkafka_test" "-p1")
add_test(RdKafkaTestBrokerLess "/home/drak/Git/Transcoder/nb/Librdkafka/tests/rdkafka_test" "-p5" "-l")
subdirs(interceptor_test)
