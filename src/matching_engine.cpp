#include "matching_engine.h"

namespace order_book {

MatchingEngine::MatchingEngine(std::size_t max_orders): pool(max_orders), bids(Side::BUY), asks(Side::SELL), lookup() {}

std::vector<Trade> MatchingEngine::add_order(const NewOrder& new_order) {
    std::vector<Trade> trades;

    Order* order = pool.allocate();
    if (!order) { // pool full
        return trades;
    }

    order->id                 = new_order.id;
    order->side               = new_order.side;
    order->price              = new_order.price;
    order->quantity           = new_order.quantity;
    order->remaining_quantity = new_order.quantity;
    order->timestamp          = new_order.timestamp;
    order->flags              = new_order.flags;

    OrderBookSide& own_side = (o->side == Side::BUY) ? bids : asks;
    OrderBookSide& opp_side = (o->side == Side::BUY) ? asks : bids;

    while (order->remaining_quantity > 0 && !opp_side.empty()) {
        std::int64_t best_price = opp_side.get_best_price();

        // check if prices cross
        bool crosses = 
        (order->side == Side::BUY && order->price >= best_price) || (order->side == Side::SELL && order->price <= best_price);

        if (!crosses) { // no more matches possible
            break;
        }

        PriceLevel* level = opp_side.get_best_price_level();
        Order* oldest = level->front(); // oldest order at that price

        std::int64_t oldest_rem = oldest->remaining_quantity;
        std::int64_t qty = (order->remaining_quantity < oldest_rem) ? order->remaining_quantity : oldest_rem;

        Trade t;
        t.taker_id  = o->id;
        t.maker_id  = resting->id;
        t.price     = resting->price;
        t.quantity  = qty;
        t.timestamp = new_order.timestamp;
        trades.push_back(t);

        order->remaining_quantity -= qty;

        if (qty == oldest_rem) {
            level->pop_front();
            opp_side.erase_level_if_empty(oldest->price);
            lookup.erase(oldest->id);
            pool.deallocate(oldest);
        } else {
            oldest->remaining_quantity = oldest_rem - qty;
            level->reduce_total_quantity(qty);
        }
    }

    if (order->remaining_quantity > 0) {
        own_side.insert_order(order);
        OrderHandle handle{ order->side, order };
        lookup.insert(order->id, handle);
    } else {
        pool.deallocate(order);
    }
    
    return trades;
}

bool MatchingEngine::cancel_order(OrderId id) {
    return false;
}

std::vector<Trade> MatchingEngine::modify_order(OrderId id, const NewOrder& new_order) {
    return {};
}

}
