#pragma once

#include <string>
#include "Inventory.hpp"
#include "Errors.hpp"

class Helmet : public InventoryItem {
    Helmet(const std::string& id, const std::string& name);
    std::string inventoryId() const;
    std::string name() const;
};

class DockStation : public InventoryItem, public EnergyConsumer {

};