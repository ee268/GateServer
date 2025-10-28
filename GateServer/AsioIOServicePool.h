#pragma once
#include "Singleton.h"
#include <boost/asio.hpp>
#include <vector>

class AsioIOServicePool : public Singleton<AsioIOServicePool>
{
	friend Singleton<AsioIOServicePool>;
public:
	using IOService = boost::asio::io_context;
	//work防止io_context没有将事件注册到socket时执行run会直接退出
	using Work = boost::asio::executor_work_guard<boost::asio::io_context::executor_type>;
	using WorkPtr = std::unique_ptr<Work>;

	~AsioIOServicePool();
	AsioIOServicePool(const AsioIOServicePool&) = delete;
	AsioIOServicePool& operator = (const AsioIOServicePool&) = delete;
	
	//使用round-robin的方式返回一个io_context
	boost::asio::io_context& GetIOService();
	
	void Stop();
private:
	//hardware_concurrency获取cpu核数
	AsioIOServicePool(std::size_t size = 2 /*std::thread::hardware_concurrency()*/);
	
	std::vector<IOService> _ioServices;
	std::vector<WorkPtr> _works;
	std::vector<std::thread> _threads;
	std::size_t _nextIOService;
};

