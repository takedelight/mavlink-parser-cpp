#include <minwindef.h>
#include <psdk_inc/_ip_types.h>
#include <psdk_inc/_socket_types.h>
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>

#include <cstdint>
#include <iostream>

extern "C" {
#include <mavlink.h>
}

namespace {
void handle_message(const mavlink_message_t &msg) {
  switch (msg.msgid) {
  case MAVLINK_MSG_ID_HEARTBEAT: {
    mavlink_heartbeat_t hb{};

    mavlink_msg_heartbeat_decode(&msg, &hb);

    std::cout << "HB sys=" << static_cast<int>(msg.sysid)
              << " type=" << static_cast<int>(hb.type)
              << " mode=" << hb.custom_mode << "\n";
    break;
  }
  case MAVLINK_MSG_ID_SYS_STATUS: {
    mavlink_sys_status_t st{};

    mavlink_msg_sys_status_decode(&msg, &st);

    std::cout << "BAT mV=" << st.voltage_battery << " load=" << st.load << "\n";
    break;
  }
  default:
    break;
  }
}

void feed_bytes(const uint8_t *data, size_t len, mavlink_status_t &status) {
  mavlink_message_t msg{};

  for (size_t i = 0; i < len; ++i) {
    if (mavlink_parse_char(MAVLINK_COMM_0, data[i], &msg, &status)) {
      handle_message(msg);
    }
  }
}

} // namespace

int main(int argc, char **argv) {

  WSADATA wsa{};

  if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
    std::cerr << "WSAStartup failed\n";
    return 1;
  }

  SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

  if (sock == INVALID_SOCKET) {
    std::cerr << "socket() failed: " << WSAGetLastError() << "\n";
    WSACleanup();
    return 1;
  }

  sockaddr_in addr{};

  addr.sin_family = AF_INET;
  addr.sin_port = htons(14550);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sock, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) ==
      SOCKET_ERROR) {
    std::cerr << "bind() failed: " << WSAGetLastError() << "\n";
    closesocket(sock);
    WSACleanup();
    return 1;
  }

  std::cout << "Listening UDP 0.0.0.0:14551...\n";

  uint8_t buf[2048]{};
  mavlink_status_t status{};

  while (true) {
    sockaddr_in from{};
    int from_len = sizeof(from);
    const int received = recvfrom(
        sock, reinterpret_cast<char *>(buf), static_cast<int>(sizeof(buf)), 0,
        reinterpret_cast<sockaddr *>(&from), &from_len);

    if (received > 0) {
      feed_bytes(buf, static_cast<size_t>(received), status);
    } else if (received == SOCKET_ERROR) {
      std::cerr << "recvfrom() failed: " << WSAGetLastError() << "\n";
      break;
    }
  }

  closesocket(sock);
  WSACleanup();
  return 0;
}
