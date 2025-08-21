// main.cpp
#include "include/orderBook.h"
#include "include/trader.h"

#include <iostream>
#include <vector>
#include <thread>
#include <memory>

using namespace StockTradingSystem;

// Define a trader function to simulate traders placing orders
void traderFunction(Trader& trader, OrderBook& orderBook) {
    Stock someStock(145, "a");
    Stock anotherStock(154, "b");
    trader.addStock(someStock);
    trader.addStock(anotherStock);
    int quantity = 25;

    // Place buy and sell orders
    std::shared_ptr<Order> buyOrder = std::make_shared<MarketOrder>(trader.getID(), someStock.getPrice(), quantity);
    buyOrder->setOrderType(OrderType::BUY);
    std::shared_ptr<Order> sellOrder = std::make_shared<MarketOrder>(trader.getID(), anotherStock.getPrice(), quantity);
    sellOrder->setOrderType(OrderType::SELL);

    trader.trade(200,205, 12, 13);

    // Add orders to the order book (OrderBook must be thread-safe or protected internally)
    orderBook.addOrder(buyOrder);
    orderBook.addOrder(sellOrder);
}

int main() {
    // Create an order book (shared by threads)
    OrderBook orderBook;

    // Create and keep traders alive in a container BEFORE spawning threads.
    int numTraders = 3;
    std::vector<Trader> traders;
    traders.reserve(numTraders);
    for (int i = 0; i < numTraders; ++i) {
        traders.emplace_back("Trader " + std::to_string(i + 1));
    }

    // Create and start trader threads (each thread references a persistent trader)
    std::vector<std::thread> traderThreads;
    traderThreads.reserve(numTraders);
    for (int i = 0; i < numTraders; ++i) {
        // pass reference to traders[i] which will remain valid until after join()
        traderThreads.emplace_back(traderFunction, std::ref(traders[i]), std::ref(orderBook));
    }   
    
    // Join trader threads BEFORE traders go out of scope
    for (auto& t : traderThreads) {
        if (t.joinable()) t.join();
    }

    // Print the order book after all trading is done
    orderBook.printOrderBook();

    return 0;
}
