#include <iostream>
#include <boost/asio.hpp>
#include <string>

using namespace boost::asio;
using ip::tcp;

int main() {
    try {
        io_context ioContext;
        tcp::socket socket(ioContext);
        tcp::resolver resolver(ioContext);
        tcp::resolver::results_type endpoints = resolver.resolve("localhost", "8080");

        connect(socket, std::begin(endpoints), std::end(endpoints));
        std::cout << "Entr login. Then  entr password" << std::endl;
        std::string inLogin, inPassword;
        std::getline(std::cin, inLogin);

        write(socket, buffer(inLogin));
        std::getline(std::cin, inPassword);
		write(socket, buffer(inPassword));
        
        std::array<char, 1024> buf;
        size_t length = socket.read_some(buffer(buf));
        
        std::string response(buf.data(), length);
        std::cout << "Response from server: \"" << response << "\"\n";
    }
    catch (const std::system_error& err) { 
        std::cerr << "Error occurred: " << err.what() << std::endl;
    }

    return 0;
}