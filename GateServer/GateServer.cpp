#include "CServer.h"
#include <iostream>
#include "ConfigMgr.h"

int main()
{
	auto& gCfgMgr = ConfigMgr::GetInst();
	std::string gate_port_str = gCfgMgr["GateServer"]["Port"];
	unsigned short gate_port = atoi(gate_port_str.c_str());

	try
	{
		unsigned short port = static_cast<unsigned short>(8080);
		net::io_context ioc{ 1 }; //推荐底层一个线程执行
		net::signal_set signals(ioc, SIGINT, SIGTERM);//监测控制台退出和Ctrl+C退出
		signals.async_wait([&ioc](const boost::system::error_code& error, int signal_number) {
			if (error) {
				return;
			}

			ioc.stop();
		});
		
		std::make_shared<CServer>(ioc, port)->Start();
		std::cout << "GateServer listen on port: " << port << std::endl;
		ioc.run();
	}
	catch (std::exception const& exp) {
		std::cerr << "Error: " << exp.what() << std::endl;
		return EXIT_FAILURE;
	}

	return 0;
}