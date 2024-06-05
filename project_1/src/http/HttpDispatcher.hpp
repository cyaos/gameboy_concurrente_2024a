// Copyright 2024 GameBoy

#ifndef HTTPDISPATCHER_H
#define HTTPDISPATCHER_H

#include <string>

#include "Dispatcher.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Socket.hpp"
#include "Structs.hpp"

class HttpDispatcher : public Dispatcher<std::string, requestResponse_t> {
 private:
  // ...
 public:
  int run() override;

  // El método consume ya esta implementado en Dispatcher.hpp

  // void consume(Socket socket) override;
  // void produce(requestResponse reqResp) override;
  // produce ya esta implementada en Producer.hpp

  //  std::string exctractKey(const requestResponse_t &rq) const override;
};

#endif  // HTTPDISPATCHER_H
