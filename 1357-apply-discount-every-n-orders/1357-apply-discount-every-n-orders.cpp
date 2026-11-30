
class Cashier {
private:
    unordered_map<int, int> priceMap;
    int n;
    int discount;
    int customerCount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        customerCount = 0;

        // Store product ID -> price
        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;

        // Calculate subtotal
        for (int i = 0; i < product.size(); i++) {
            bill += priceMap[product[i]] * amount[i];
        }

        // Count current customer
        customerCount++;

        // Apply discount to every nth customer
        if (customerCount % n == 0) {
            bill = bill * (100 - discount) / 100.0;
        }

        return bill;
    }
};
