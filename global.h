#pragma once
#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <QObject>
#include <thread>
#include <mutex>
#ifndef TEST_H
#define TEST_H
using namespace std;

extern int mainss;


template <typename  T>
class threadQueue
{
public:
	threadQueue() {};
	~threadQueue() {};

	int size()
	{
		return q.size();
	}

	void push(T str)
	{
		std::lock_guard<std::mutex> lock(mtx);
		q.push(str);
	}

	void pop()
	{
		std::lock_guard<std::mutex> lock(mtx);
		q.pop();
	}

	void pop_front(T &data)
	{
		std::lock_guard<std::mutex> lock(mtx);
		data = q.front();
		q.pop();
	}

	T front()
	{
		std::lock_guard<std::mutex> lock(mtx);
		return  q.front();
	}

	std::mutex mtx;
private:
	queue<T> q;
};

static threadQueue<std::vector<int>> recvQueue;
static threadQueue<string> moveTcpRecvQueue;
static threadQueue<string> setupTcpRecvQueue;

//static queue<std::vector<int>> recvQueue;
//static queue<string> moveTcpRecvQueue;
//static queue<string> setupTcpRecvQueue;

//static std::queue<vector<int>> 
static bool threadStartFlag = false;


static vector<int> BatteryPower = { 0x01, 0x03, 0x02, 0xFF, 0x00, 0x01, 0xB5, 0x82 };	//查询剩余电量
static vector<int> goBattery = { 0x01, 0x06, 0x01, 0xF6, 0x00, 0x01, 0xA9, 0xC4 };		//设置充电站
static vector<int> executePath = { 0x01, 0x06, 0x02, 0x33, 0x00, 0x01, 0xB9, 0xBD };	//执行路径
static vector<int> checkStationID = { 0x01, 0x03, 0x02, 0xF3, 0x00, 0x01, 0x75, 0x81 };	//查询当前站点号
static vector<int> changeROSMode = { 0x01, 0x06, 0x01, 0x90, 0x00, 0x03, 0xC8, 0x1A };	//切换ROS模式
static vector<int> changeHandMode = { 0x01, 0x06, 0x01, 0x90, 0x00, 0x00, 0x88, 0x1B };	//切换手动模式
static vector<int> toforward = { 0x01, 0x06, 0x01, 0x37, 0x00, 0x01, 0xF8, 0x38 };		//手动前进
static vector<int> forwardStop = { 0x01, 0x06, 0x01, 0x37, 0x00, 0x00, 0x39, 0xf8 };	//手动前进暂停
static vector<int> retreat = { 0x01, 0x06, 0x01, 0x38, 0x00, 0x01, 0xC8, 0x3B };		//手动后退
static vector<int> retreatStop = { 0x01, 0x06, 0x01, 0x38, 0x00, 0x00, 0x09, 0xfB };	//手动后退暂停
static vector<int> leftRotate = { 0x01, 0x06, 0x01, 0x39, 0x00, 0x01, 0x99, 0xFB };		//手动左旋
static vector<int> leftRotateStop = { 0x01, 0x06, 0x01, 0x39, 0x00, 0x00, 0x58, 0x3B };	//手动左旋停止
static vector<int> rightRotate = { 0x01, 0x06, 0x01, 0x3A, 0x00, 0x01, 0x69, 0xFB };	//手动右旋
static vector<int> rightRotateStop = { 0x01, 0x06, 0x01, 0x3A, 0x00, 0x00, 0xA8, 0x3B };//手动右旋停止
static vector<int> taskFlowRun = { 0x01, 0x06, 0x00, 0x2B, 0x00, 0x01, 0x38, 0x02 };	//ROS模式下任务流启动
static vector<int> taskFlowStop = { 0x01, 0x06, 0x00, 0x2C, 0x00, 0x01, 0x89, 0xC3 };	//ROS模式下任务流停止
static vector<int> taskFlow = { 0x01, 0x06, 0x01, 0xF6, 0x00, 0x01, 0xA9, 0xC4 };		//ROS模式下设置任务流
static vector<int> taskFlowStart = { 0x01, 0x06, 0x02, 0x33, 0x00, 0x01, 0xB9, 0xBD };	//ROS模式下任务流重新执行
static vector<int> getTaskStatus = { 0x01, 0x03, 0x02, 0xF7, 0x00, 0x01, 0x34, 0x40 };	//ROS模式下检测任务状态
static vector<int> movePointStation = { 0x01, 0x06, 0x00, 0x28, 0x00, 0x00, 0xC8, 0x02 };//ROS模式下移动到某个站点
static vector<int> moveCharge = { 0x01, 0x06, 0x01, 0xF6, 0x00, 0x02, 0xE9, 0xC5 };		//ROS模式下充电任务
static vector<int> closeChargeIO = { 0x01, 0x06, 0x01, 0xF6, 0x00, 0x02, 0xE9, 0xC5 };	//ROS模式下关闭充电刷IO
static vector<int> CHETOUTOStation2 = { 0x01, 0x06, 0x01, 0xF6, 0x00, 0x04, 0x69, 0xC7 };//ROS模式下车头指向站点2

static vector<int> openArray = { 0x01, 0x06, 0x01, 0x03, 0x03, 0x28, 0x78, 0xD8 };
static vector<int> closeArray = { 0x01, 0x06, 0x01, 0x03, 0x00, 0x00, 0x78, 0x36 };
static vector<int> speed = { 0x01, 0x06, 0x01, 0x04, 0x00, 0x32, 0x48, 0x22 };
static vector<int> jiaInitArray = { 0x01, 0x06, 0x01, 0x00, 0x00, 0x01, 0x49, 0xf6 };

static char chargeOUT[12] = {0x01, 0x63, 0x00, 0x00, 0x00, 0x06, 0x01, 0x06, 0x00, 0x02, 0x00, 0x01};//充电头伸出
static char chargeIN[12] = { 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x01, 0x06, 0x00, 0x03, 0x00, 0x01 };//充电头缩回
static char chargeSTATUS[12] = { 0x01, 0x07, 0x00, 0x00, 0x00, 0x06, 0x01, 0x03, 0x00, 0x00, 0x00, 0x0a };//充电头状态

static std::string flowStart = R"({
										"task_id": 2,
										"task_name": "22",		
										"direction": 0,
										"steps": [
													{
														"step_id": 1,
														"action_type": "voice",
														"parameters": "{\"text\":\"\u51fa\u53d1\u4e86\"}"
													},
													{
														"step_id": 2,
														"action_type": "open_obstacle"
													},
													{											
														"step_id": 3,
														"action_type": "speed_turtle"
													},
													{												
														"step_id": 4,
														"action_type": "roate_to_node_angle",
														"parameters": "{\"nodeid\":7}"
													},
													{
														"step_id": 5,
														"action_type": "move_to_node",
														"parameters": "{\"node_id\":8}"
													}
												]
										})";

static std::string stop = R"({
		"command": "pause",
        "value": "true"
})";

static std::string start = R"({
		"command": "pause",
        "value": "false"
})";

static std::string openOUTPUT1 = R"({
	"task_id": 4,
    "task_name": "456",
    "direction": 0,
    "steps": [
        {
			"step_id": 1,
			"action_type": "output_open",
			"parameters": "{\"index\":1}"
        }
    ]	
})";

static std::string closeOUTPUT1 = R"({
	"task_id": 5,
    "task_name": "567",
    "direction": 0,
    "steps": [
        {
			"step_id": 1,
			"action_type": "output_close",
			"parameters": "{\"index\":1}"
        }
    ]	
})";

static std::string chongdian = R"({
										"task_id": 3,
										"task_name": "33",		
										"direction": 0,
										"steps": [
													{
														"step_id": 1,
														"action_type": "voice",
														"parameters": "{\"text\":\"\u5145\u7535\"}"
													},
													{
														"step_id": 2,
														"action_type": "speed_low"
													},
													{
														"step_id": 3,
														"action_type": "open_obstacle"
													},
													{
														"step_id": 4,
														"action_type": "move_to_node",
														"parameters": "{\"node_id\":58}"
													},
													{
														"step_id": 5,
														"action_type": "roate_to_node_angle",
														"parameters": "{\"nodeid\":59}"
													},
													{
														"step_id": 6,
														"action_type": "close_obstacle"
													},
													{											
														"step_id": 7,
														"action_type": "speed_turtle"
													},
													{
														"step_id": 8,
														"action_type": "move_to_node",
														"parameters": "{\"node_id\":59}"
													},
													{
														"step_id": 9,
														"action_type": "roate_to_node_angle",
														"parameters": "{\"nodeid\":59}"
													},
													{
														"step_id": 10,
														"action_type": "output_open",
														"parameters": "{\"index\":1}"
													}
												]
										})";


static std::string xiehuoTask = R"({
										"task_id": 7,
										"task_name": "77",		
										"direction": 0,
										"steps": [
													{
														"step_id": 1,
														"action_type": "voice",
														"parameters": "{\"text\":\"\u51fa\u53d1\u5378\u8d27\"}"
													},
													{
														"step_id": 2,
														"action_type": "open_obstacle"
													},
													{
														"step_id": 3,
														"action_type": "speed_low"
													},
													{
														"step_id": 4,
														"action_type": "move_to_node",
														"parameters": "{\"node_id\":66}"
													},
													{
														"step_id": 5,
														"action_type": "roate_to_node_angle",
														"parameters": "{\"nodeid\":66}"
													}
												]
										})";




static std::queue<string> errorInfoQueue;

template <typename F>
//等待标志位更改
static int waitflag(F func, float waitTime)
{
	auto lastTime = std::chrono::system_clock::now();
	auto duration = lastTime.time_since_epoch();
	auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
	while (1)
	{
		if (func() == true)
		{
			return true;
		}
		auto nowTime = std::chrono::system_clock::now();
		auto nowDuration = nowTime.time_since_epoch();
		auto nowMillis = std::chrono::duration_cast<std::chrono::milliseconds>(nowDuration).count();
		if (nowMillis - millis > waitTime * 1000)
		{
			return false;
		}
	}
}
//static bool startWorkFlag = false;



#endif // !12


