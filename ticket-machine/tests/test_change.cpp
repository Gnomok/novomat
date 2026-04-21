#include <regex>
#include <gtest/gtest.h>
#include "../server/ticket_manager.h"

// Test 1: Normal change calculation
TEST(ChangeAlgorithmTest, BasicChange) {
    TicketManager mgr;
    mgr.addCoins(2.00, 1);
    mgr.addCoins(1.00, 5);
    mgr.addCoins(0.50, 2);
    
    auto change = mgr.calculateChange(1.50);
    
    EXPECT_FALSE(change.empty());
    
    double total = 0;
    for(double c : change) { 
        total += c;
    }
    
    EXPECT_NEAR(total, 1.50, 0.01);
    
    // should use minimum coins: 1x1.00 + 1x0.50
    EXPECT_EQ(change.size(), 2);
}

// Test 2: Exact amount (no change needed)
TEST(ChangeAlgorithmTest, NoChangeNeeded) {
    TicketManager mgr;
    
    auto change = mgr.calculateChange(0.0);
    
    EXPECT_TRUE(change.empty());
}

// Test 3: Cannot give change
TEST(ChangeAlgorithmTest, CannotGiveChange) {
    TicketManager mgr;
    mgr.addCoins(2.00, 10);
    
    // 0.03 cannot be represented with available denominations.
    auto change = mgr.calculateChange(0.03);
    
    EXPECT_TRUE(change.empty());
}

// Test 4: Large change
TEST(ChangeAlgorithmTest, LargeChange) {
    TicketManager mgr;
    mgr.addCoins(2.00, 5);
    mgr.addCoins(1.00, 10);
    mgr.addCoins(0.50, 5);
    mgr.addCoins(0.20, 10);
    
    auto change = mgr.calculateChange(5.70);
    
    EXPECT_FALSE(change.empty());
    
    double total = 0;
    for(double c : change) {
        total += c;
    }
    
    EXPECT_NEAR(total, 5.70, 0.01);
}

// Test 5: Complete purchase scenario
TEST(TicketPurchaseTest, SuccessfulPurchase) {
    TicketManager mgr;
    mgr.addTickets("Normal", 3.50, 1);
    mgr.addCoins(2.00, 1);
    mgr.addCoins(1.00, 5);
    mgr.addCoins(0.50, 2);
    
    auto tickets = mgr.getAvailableTickets();
    EXPECT_EQ(tickets.size(), 1);
    
    int ticket_id = mgr.reserveTicket(tickets[0].id);
    EXPECT_GE(ticket_id, 0);
    
    auto [success, change] = mgr.completePurchase(
        ticket_id,
        5.00,
        "Jan Kowalski"
    );
    
    EXPECT_TRUE(success);
    EXPECT_NEAR(change, 1.50, 0.01);
}

// Test 6: Insufficient payment
TEST(TicketPurchaseTest, InsufficientPayment) {
    TicketManager mgr;
    mgr.addTickets("Normal", 3.50, 1);
    
    auto tickets = mgr.getAvailableTickets();
    int ticket_id = mgr.reserveTicket(tickets[0].id);
    EXPECT_GE(ticket_id, 0);
    
    auto [success, change] = mgr.completePurchase(
        ticket_id,
        2.00,  // not enough
        "Test User"
    );
    
    EXPECT_FALSE(success);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    int final_result = RUN_ALL_TESTS();
    return final_result;
}