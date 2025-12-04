#pragma once

#include <flat_map>
#include <cstdint>
#include "order.h"
#include "price_level.h"

namespace order_book {

// collection of price levels for each side of the market
class OrderBookSide {
private:
    Side side;
    std::flat_map<std::int64_t, PriceLevel> levels; // contiguous => good cache usage
public:
    explicit OrderBookSide(Side side);

    bool empty() const;

    void insert_order(Order* order);

    std::int64_t get_best_price() const;

    PriceLevel* get_best_price_level();
    const PriceLevel* get_best_price_level() const;

    PriceLevel* find_price_level(std::int64_t price);
    void erase_level_if_empty(std::int64_t price);
};

}