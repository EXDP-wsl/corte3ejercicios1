#include <iostream>
#include <unordered_map>
#include <set>
using namespace std;

class AuctionSystem {
    unordered_map<int, set<pair<int, int>>> items;
    unordered_map<int, unordered_map<int, int>> bids;

public:
    void addBid(int userId, int itemId, int amount) {
        bool usuarioYaOferto = (bids[itemId].count(userId) > 0);

        if (usuarioYaOferto == true) {
            int ofertaAnterior = bids[itemId][userId];
            items[itemId].erase({ofertaAnterior, userId});
        }

        bids[itemId][userId] = amount;
        items[itemId].insert({amount, userId});
    }

    void updateBid(int userId, int itemId, int newAmount) {
        int ofertaVieja = bids[itemId][userId];

        items[itemId].erase({ofertaVieja, userId});

        bids[itemId][userId] = newAmount;
        items[itemId].insert({newAmount, userId});
    }

    void removeBid(int userId, int itemId) {
        int valorOferta = bids[itemId][userId];

        items[itemId].erase({valorOferta, userId});
        bids[itemId].erase(userId);
    }

    int getHighestBidder(int itemId) {
        bool noHayOfertas = items[itemId].empty();

        if (noHayOfertas == true) {
            return -1;
        }

        auto iteradorAlUltimo = prev(items[itemId].end());
        int idGanador = iteradorAlUltimo->second;

        return idGanador;
    }
};

int main() {
    AuctionSystem a;

    a.addBid(1, 7, 5);
    a.addBid(2, 7, 6);

    int ganador = a.getHighestBidder(7);
    cout << "Mayor: " << ganador << endl;

    return 0;
}
