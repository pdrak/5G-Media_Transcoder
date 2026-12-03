/**
	networking_kafka_consumer.h

	A header only Librdkafka consumer functionality wrapper based on "librdkafka/examples/rdkafka_consumer_example.c".

	@author Petros Drakoulis
 
    Example constructor inputs: "0.0.0.0:32768", "topic:partition" (CONSUMER NEEDS PARTITION!)
	Usage: Create an object of the class and call the poll_receive() function in a loop.
*/

#pragma once

#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include "rdkafka.h"
#include <iostream>
#include <ctime>
#include <vector>
#include <cstring>

#define SUPPRESS_MESSAGES
#define MS_WAIT_TO_POLL 0

static int run = 1;
static rd_kafka_t *rk;
static int wait_eof = 0;
static int quiet = 0;
static rd_kafka_resp_err_t err;
static rd_kafka_topic_partition_list_t *topics;

static enum
{
	OUTPUT_HEXDUMP,
	OUTPUT_RAW,
} output = OUTPUT_HEXDUMP;

class networking_kafka_consumer final
{
	static void stop (int sig)
	{
        if (!run)
                exit(1);
		
		run = 0;
		fclose(stdin); /* abort fgets() */
	}

	static void print_partition_list (FILE *fp,
									  const rd_kafka_topic_partition_list_t
									  *partitions)
	{
			int i;
			for (i = 0 ; i < partitions->cnt ; i++) {
					fprintf(stderr, "%s %s [%" PRId32"] offset %" PRId64,
							i > 0 ? ",":"",
							partitions->elems[i].topic,
							partitions->elems[i].partition,
				partitions->elems[i].offset);
			}
			fprintf(stderr, "\n");

	}

	static void rebalance_cb (rd_kafka_t *rk,
							  rd_kafka_resp_err_t err,
				  rd_kafka_topic_partition_list_t *partitions,
							  void *opaque)
	{

		fprintf(stderr, "%% Consumer group rebalanced: ");

		switch (err)
		{
		case RD_KAFKA_RESP_ERR__ASSIGN_PARTITIONS:
			fprintf(stderr, "assigned:\n");
			print_partition_list(stderr, partitions);
			rd_kafka_assign(rk, partitions);
			wait_eof += partitions->cnt;
			break;

		case RD_KAFKA_RESP_ERR__REVOKE_PARTITIONS:
			fprintf(stderr, "revoked:\n");
			print_partition_list(stderr, partitions);
			rd_kafka_assign(rk, NULL);
			wait_eof = 0;
			break;

		default:
			fprintf(stderr, "failed: %s\n",
							rd_kafka_err2str(err));
					rd_kafka_assign(rk, NULL);
			break;
		}
	}

	static void sig_usr1 (int sig)
	{
		rd_kafka_dump(stdout, rk);
	}
	
public:
	networking_kafka_consumer(std::string _brokers, std::string _topic)
	{
		char mode = 'C';
		char* brokers = (char*)_brokers.c_str();
		char* topic = (char*)_topic.c_str();
		char* group = (char*)(std::to_string(std::time(0)).c_str()); // make a unique groupid at runtime.
		
		rd_kafka_conf_t *conf;
		rd_kafka_topic_conf_t *topic_conf;
		char errstr[512];
		char tmp[16];
		rd_kafka_resp_err_t err;
		rd_kafka_topic_partition_list_t *topics;
		int is_subscription;
		int i;

		quiet = !isatty(STDIN_FILENO);

		/* Kafka configuration */
		conf = rd_kafka_conf_new();

		/* Quick termination */
		snprintf(tmp, sizeof(tmp), "%i", SIGIO);
		rd_kafka_conf_set(conf, "internal.termination.signal", tmp, NULL, 0);

		/* Topic configuration */
		topic_conf = rd_kafka_topic_conf_new();

		signal(SIGINT, stop);
		signal(SIGUSR1, sig_usr1);

			/*
			 * Client/Consumer group
			 */

			if (strchr("CO", mode))
			{
					if (rd_kafka_conf_set(conf, "group.id", group,
										  errstr, sizeof(errstr)) !=
						RD_KAFKA_CONF_OK) {
							fprintf(stderr, "%% %s\n", errstr);
							exit(1);
					}

					/* Consumer groups always use broker based offset storage */
					if (rd_kafka_topic_conf_set(topic_conf, "offset.store.method",
												"broker",
												errstr, sizeof(errstr)) !=
						RD_KAFKA_CONF_OK) {
							fprintf(stderr, "%% %s\n", errstr);
							exit(1);
					}

					/* Set default topic config for pattern-matched topics. */
					rd_kafka_conf_set_default_topic_conf(conf, topic_conf);

					/* Callback called on partition assignment changes */
					rd_kafka_conf_set_rebalance_cb(conf, rebalance_cb);
			}

			/* Create Kafka handle */
			if (!(rk = rd_kafka_new(RD_KAFKA_CONSUMER, conf,
									errstr, sizeof(errstr))))
			{
					fprintf(stderr,
							"%% Failed to create new consumer: %s\n",
							errstr);
					exit(1);
			}

			/* Add brokers */
			if (rd_kafka_brokers_add(rk, brokers) == 0)
			{
					fprintf(stderr, "%% No valid brokers specified\n");
					exit(1);
			}

			/* Redirect rd_kafka_poll() to consumer_poll() */
			rd_kafka_poll_set_consumer(rk);

			topics = rd_kafka_topic_partition_list_new(1);
			is_subscription = 1;

					/* Parse "topic[:part] */
					char *t;
					int32_t partition = -1;

					if ((t = strstr(topic, ":"))) {
							*t = '\0';
							partition = atoi(t+1);
							is_subscription = 0; /* is assignment */
							wait_eof++;
					}

					rd_kafka_topic_partition_list_add(topics, topic, partition);
			

			if (mode == 'O') {
					/* Offset query */

					err = rd_kafka_committed(rk, topics, 5000);
					if (err) {
							fprintf(stderr, "%% Failed to fetch offsets: %s\n",
									rd_kafka_err2str(err));
							exit(1);
					}

					for (i = 0 ; i < topics->cnt ; i++) {
							rd_kafka_topic_partition_t *p = &topics->elems[i];
							printf("Topic \"%s\" partition %" PRId32,
								   p->topic, p->partition);
							if (p->err)
									printf(" error %s",
										   rd_kafka_err2str(p->err));
							else {
									printf(" offset %" PRId64"",
										   p->offset);

									if (p->metadata_size)
											printf(" (%d bytes of metadata)",
												   (int)p->metadata_size);
							}
							printf("\n");
					}
			}

			if (is_subscription) {
					fprintf(stderr, "%% Subscribing to %d topics\n", topics->cnt);

					if ((err = rd_kafka_subscribe(rk, topics))) {
							fprintf(stderr,
									"%% Failed to start consuming topics: %s\n",
									rd_kafka_err2str(err));
							exit(1);
					}
			} else {
#ifndef SUPPRESS_MESSAGES
					fprintf(stderr, "%% Assigning %d partitions\n", topics->cnt);
#endif
					if ((err = rd_kafka_assign(rk, topics))) {
							fprintf(stderr,
									"%% Failed to assign partitions: %s\n",
									rd_kafka_err2str(err));
					}
			}
	}
	
	bool poll_receive(std::vector<char>& buffer) // Returns true if a message has been received.
	{
		rd_kafka_message_t* rkmessage;
		rkmessage = rd_kafka_consumer_poll(rk, MS_WAIT_TO_POLL);
		
		if(rkmessage && !rkmessage->err)
		{
			buffer.resize(rkmessage->len);
			std::memcpy(buffer.data(), rkmessage->payload, rkmessage->len);
			rd_kafka_message_destroy(rkmessage);
			
			return true;
		}
		else
		{
			buffer.clear();
			
			return false;
		}
	}
	
	~networking_kafka_consumer()
	{
		err = rd_kafka_consumer_close(rk);
        if (err)
                fprintf(stderr, "%% Failed to close consumer: %s\n",
                        rd_kafka_err2str(err));
        else
                fprintf(stderr, "%% Consumer closed\n");

        rd_kafka_topic_partition_list_destroy(topics);

        /* Destroy handle */
        rd_kafka_destroy(rk);

		/* Let background threads clean up and terminate cleanly. */
		run = 5;
		while (run-- > 0 && rd_kafka_wait_destroyed(3 * 1000) == -1) /* wait for max 3 seconds */
			printf("Waiting for librdkafka to decommission\n");
		if (run <= 0)
			rd_kafka_dump(stdout, rk);
	}
};