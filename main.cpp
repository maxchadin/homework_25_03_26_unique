template<typename T>
void unique_safe(T* a, size_t& s) {
     // T() - Должен быть допустим (если массив создается заранее).
     // T(const T&) - Конструктор копирования (для передачи/создания элементов).
     // operator==(T, T) - Оператор сравнения (должен возвращать bool или приводимый к нему тип).
     // operator=(T) - Оператор присваивания (копирующий или перемещающий).
     // ~T() - Деструктор (не должен выбрасывать исключений для базовой гарантии).
    if (s <= 1) return;
    size_t dest_idx = 0;
    
    try {
        for (size_t i = 1; i < s; ++i) {
            // Требует: operator==
            if (!(a[dest_idx] == a[i])) {
                ++dest_idx;
                if (dest_idx != i) {
                    // Требует: operator= (copy или move)
                    a[dest_idx] = std::move(a[i]); 
                }
            }
        }
        s = dest_idx + 1; 
    } catch (...) {
        // Базовая гарантия: s сохраняет количество валидных элементов
        s = dest_idx + 1; 
        throw;
    }
}
