#pragma once
#include "const.h"

class HttpConnection: public std::enable_shared_from_this<HttpConnection>
{
	friend class LogicSystem;
public:
	HttpConnection(boost::asio::io_context& ioc);
	void Start();

	tcp::socket& GetSocket();

private:
	void CheckDeadline();
	void WriteResponse();
	void HandleReq();
	void PreParseGetParam();

	tcp::socket _socket;
	beast::flat_buffer _buffer{ 8192 }; //接收数据
	http::request<http::dynamic_body> _request; //接收请求，请求体类型为任意类型（dynamic_body）
	http::response<http::dynamic_body> _response; //回复请求同上
	net::steady_timer _deadline {
		_socket.get_executor(), std::chrono::seconds(60)
	};
	std::string _get_url;
	std::unordered_map<std::string, std::string> _get_params;
};

