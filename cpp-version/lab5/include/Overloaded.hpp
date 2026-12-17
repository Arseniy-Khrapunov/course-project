#pragma once

namespace station
{

// Собирает несколько лямбд в один объект: все их operator() становятся перегрузками одного.
// Нужен для std::visit: для каждого типа варианта — своя лямбда.
template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...; // все operator() лямбд — перегрузки одного
};

// подсказка для вывода шаблонных параметров (нужна компиляторам до полной поддержки C++20)
template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

} // namespace station
