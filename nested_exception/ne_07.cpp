template <typename E>
void my_rethrow_if_nested(const E& ex)
{
    if constexpr (
        std::is_polymorphic_v<E> &&
        (!std::is_base_of_v<std::nested_exception, E> ||
         std::is_convertible_v<
             const E*,
             const std::nested_exception*>))
    {
        if (auto ptr =
            dynamic_cast<const std::nested_exception*>(
                std::addressof(ex)))
        {
            ptr->rethrow_nested();
        }
    }
}
Buradaki compile-time kontrolün a
