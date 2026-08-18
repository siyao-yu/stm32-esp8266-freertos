#include <string.h>
#include "device_socket.h"
#include "MQTTClient.h"

#define PC_MQTT_BROKER_IP "192.168.0.152"
#define PC_MQTT_BROKER_PORT 1883

static void messageArrived(MessageData* md)
{
	static int cnt = 0;
	MQTTMessage* m = md->message;
	char buf[256];

	snprintf(buf, sizeof(buf), "get msg %d: %s", cnt++, (char *)m->payload);
	printf("sub %s\r\n",buf);
}

static void test1(void)
{
	int subsqos = 2;
	Network n;
	MQTTClient c;
	int rc = 0;
	char* sub_topic = "/topic/humiture";
	char* pub_topic = "/topic/temp";
	MQTTPacket_willOptions wopts;
	unsigned char buf[256];
	unsigned char readbuf[256];
	char pubbuf[256];
	int cnt = 0;
	int wait_seconds;

	MQTTMessage pubmsg;

	NetworkInit(&n);

	while (0 != NetworkConnect(&n, PC_MQTT_BROKER_IP, PC_MQTT_BROKER_PORT))
	{
		printf("Re-Connect TCP/Port ...\r\n");
		//Draw_String(0, 64, "Re-Connect TCP/Port ...", 0xff0000, 0);
		vTaskDelay(100);
	}
  
	MQTTClientInit(&c, &n, 1000, buf,  sizeof(buf), readbuf,  sizeof(readbuf));

	MQTTPacket_connectData data = MQTTPacket_connectData_initializer;
	data.willFlag = 1;
	data.clientID.cstring = "stm32_iot_client";
	data.username.cstring = "YOUR_MQTT_USERNAME";
	data.password.cstring = "YOUR_MQTT_PASSWORD";

	data.keepAliveInterval = 20;
	data.cleansession = 1;

	data.will.message.cstring = "will message";
	data.will.qos = 1;
	data.will.retained = 0;
	data.will.topicName.cstring = "will topic";
	printf("Connect MQTT Broker ...\r\n");

	while (SUCCESS != MQTTConnect(&c, &data))
	{
		printf("Re-Connect MQTT Broker ...\r\n");
		vTaskDelay(1000);
	}
	printf("MQTTSubscribe ...\r\n");
	rc = MQTTSubscribe(&c, sub_topic, subsqos, messageArrived);

	while (1)
	{
		memset(&pubmsg, '\0', sizeof(pubmsg));
		sprintf(pubbuf, "msg from H5, %d", cnt++);
		pubmsg.payload = pubbuf;
		pubmsg.payloadlen = strlen(pubbuf);
		pubmsg.qos = 0;
		pubmsg.retained = 0;
		pubmsg.dup = 0;
	  printf("isconnected=%d\r\n", c.isconnected); 
		rc = MQTTPublish(&c, pub_topic, &pubmsg);
		if(rc != 0)
		{
			printf("publish err %d\r\n",rc);
		}
		  /* wait for the message to be received */
		wait_seconds = 10;
		while (wait_seconds-- > 0)
		{
			MQTTYield(&c, 100);
		}
		
	}

}


/**********************************************************************
 * 函数名称： MQTTClientTask
 * 功能描述： MQTTClient任务
 ***********************************************************************/
void MQTTClientTask( void *pvParameters )	
{
    int err;


	at_init("stm32_f4_uart2");

	while (1)
	{
		err = at_connect_ap("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
		if (!err)
			break;
		else
		{
			vTaskDelay(1000);
		}
	}

	while (1)
	{
		test1();
	}

    vTaskDelete(NULL);
}


