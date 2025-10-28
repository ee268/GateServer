#include "AsioIOServicePool.h"
AsioIOServicePool::AsioIOServicePool(std::size_t size) 
	: _ioServices(size)
	, _threads(size)
	, _nextIOService(0)
{
	for (std::size_t i = 0; i < size; ++i) {
		_works.emplace_back(std::make_unique<Work>(boost::asio::make_work_guard(_ioServices[i].get_executor())));
		//_works.push_back(boost::asio::make_work_guard(_ioServices[i].get_executor()));
	}

	for (std::size_t i = 0; i < _ioServices.size(); ++i) {
		_threads.emplace_back([this, i]() {
			_ioServices[i].run();
		});
	}
}

AsioIOServicePool::~AsioIOServicePool() {
	Stop();
	std::cout << "AsioIOServicePool destruct" << std::endl;
}

boost::asio::io_context& AsioIOServicePool::GetIOService() {
	auto& service = _ioServices[_nextIOService++];
	if (_nextIOService == _ioServices.size()) {
		_nextIOService = 0;
	}

	return service;
}

void AsioIOServicePool::Stop() {
	for (auto& work : _works) {
		work.reset();
	}

	for (auto& t : _threads) {
		t.join();
	}
}