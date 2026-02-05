add_library(Socket STATIC)
target_sources(Socket PUBLIC FILE_SET CXX_MODULES FILES socket.cppm stream.cppm tcpclient.cppm sslwrapper.cppm)
enable_cxx_warnings(Socket)
