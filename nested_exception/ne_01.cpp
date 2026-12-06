class NestedExceptionModel {
    std::exception_ptr captured_;

public:
    NestedExceptionModel() noexcept
        : captured_(std::current_exception())
    {
    }

    std::exception_ptr nested_ptr() const noexcept
    {
        return captured_;
    }
};
