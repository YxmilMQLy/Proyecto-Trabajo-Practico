#include <iostream>
#include <vector>
#include <optional>
#include <cstdint>
#include <string>

template<class T>
class SlotMap {
    struct Slot { std::optional<T> value; std::uint32_t generation = 1; };
    std::vector<Slot> slots;
    std::vector<std::size_t> free_slots;
public:
    struct Handle { std::size_t index; std::uint32_t generation; };

    Handle insert(const T& value) {
        std::size_t i;
        if (free_slots.empty()) { i = slots.size(); slots.emplace_back(); }
        else { i = free_slots.back(); free_slots.pop_back(); }
        slots[i].value = value;
        return {i, slots[i].generation};
    }
    bool erase(Handle h) {
        if (h.index >= slots.size()) return false;
        Slot& s = slots[h.index];
        if (!s.value || s.generation != h.generation) return false;
        s.value.reset(); ++s.generation;
        if (s.generation == 0) ++s.generation;
        free_slots.push_back(h.index); return true;
    }
    T* get(Handle h) {
        if (h.index >= slots.size()) return nullptr;
        Slot& s = slots[h.index];
        if (!s.value || s.generation != h.generation) return nullptr;
        return &*s.value;
    }
    void destroy() { slots.clear(); free_slots.clear(); }
    void visualizar() const {
        std::cout << "\n--- SLOTMAP ---\n";
        for (std::size_t i = 0; i < slots.size(); ++i) {
            std::cout << "Slot " << i << " gen=" << slots[i].generation << " ";
            if (slots[i].value) std::cout << "OCUPADO: " << *slots[i].value;
            else std::cout << "LIBRE";
            std::cout << '\n';
        }
    }
};
int main() {
    SlotMap<std::string> m;
    auto a = m.insert("Elemento A");
    auto b = m.insert("Elemento B");
    m.visualizar();
    if (auto *p = m.get(a)) std::cout << "get(a): " << *p << '\n';
    m.erase(b); m.visualizar();
    auto c = m.insert("Elemento C"); (void)c; m.visualizar();
    if (!m.get(b)) std::cout << "Handle b invalidado correctamente.\n";
    m.destroy(); std::cout << "SlotMap destruido.\n";
    return 0;
}
