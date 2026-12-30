#include "bits/stdc++.h"

using namespace std;

struct PlaceHolder {};
inline PlaceHolder __;

template <typename T>
constexpr bool is_custom_placeholder_v = is_same_v<decay_t<T>, PlaceHolder>;


template <typename F, typename... BoundArgs> class Bind;

// template <typename T> struct isBind

template <typename T> struct isBind : false_type {};
template <typename F, typename... BoundArgs> struct isBind<Bind<F, BoundArgs...>> : true_type {};
template <typename T> inline constexpr bool is_bind_v = isBind<decay_t<T>>::value;

struct TupleConstructorTag {};

template <size_t AIdx, typename ATuple, size_t... Is>
constexpr auto tail_of_args_impl(ATuple&& a, index_sequence<Is...>) {
    return make_tuple(get<AIdx + Is>(forward<ATuple>(a))...);
}

template <size_t AIdx, typename ATuple>
constexpr auto tail_of_args(ATuple&& a) {
    constexpr size_t a_size = tuple_size_v<remove_reference_t<ATuple>>;
    if constexpr (AIdx >= a_size) {
        return tuple<>{};
    } else {
        return tail_of_args_impl<AIdx>(forward<ATuple>(a), make_index_sequence<a_size - AIdx>{});
    }
}

template <typename BTuple, typename ATuple, size_t BIdx, size_t AIdx>
struct MergeImpl {
    static constexpr auto do_merge(BTuple&& b, ATuple&& a) {
        constexpr size_t b_size = tuple_size_v<remove_reference_t<BTuple>>;
        constexpr size_t a_size = tuple_size_v<remove_reference_t<ATuple>>;

        if constexpr (BIdx == b_size) {
            return tail_of_args<AIdx>(forward<ATuple>(a));
        } else {
            using BElem = decltype(get<BIdx>(forward<BTuple>(b)));
            
            if constexpr (is_custom_placeholder_v<BElem>) {
                if constexpr (AIdx < a_size) {
                    return tuple_cat(
                        make_tuple(get<AIdx>(forward<ATuple>(a))),
                        MergeImpl<BTuple, ATuple, BIdx + 1, AIdx + 1>::do_merge(forward<BTuple>(b), forward<ATuple>(a))
                    );
                } else {
                    return tuple_cat(
                        make_tuple(PlaceHolder{}),
                        MergeImpl<BTuple, ATuple, BIdx + 1, AIdx>::do_merge(forward<BTuple>(b), forward<ATuple>(a))
                    );
                }
            } else {
                return tuple_cat(
                    make_tuple(get<BIdx>(forward<BTuple>(b))),
                    MergeImpl<BTuple, ATuple, BIdx + 1, AIdx>::do_merge(forward<BTuple>(b), forward<ATuple>(a))
                );
            }
        }
    }
};

template <typename BTuple, typename ATuple>
constexpr auto merge_args(BTuple&& b, ATuple&& a) {
    return MergeImpl<BTuple, ATuple, 0, 0>::do_merge(forward<BTuple>(b), forward<ATuple>(a));
}

template <typename Callable, typename Tuple, size_t... Is>
constexpr decltype(auto) apply_or_bind_impl(Callable&& c, Tuple&& t, index_sequence<Is...>) {
    if constexpr (is_invocable_v<Callable, decltype(get<Is>(forward<Tuple>(t)))...>) {
        return invoke(forward<Callable>(c), get<Is>(forward<Tuple>(t))...);
    } else {
        using NewBindType = Bind<decay_t<Callable>, decay_t<decltype(get<Is>(forward<Tuple>(t)))>...>;
        return NewBindType(TupleConstructorTag{}, forward<Callable>(c), forward<Tuple>(t));
    }
}

template <typename Callable, typename Tuple>
constexpr decltype(auto) apply_or_bind(Callable&& c, Tuple&& t) {
    return apply_or_bind_impl(
        forward<Callable>(c),
        forward<Tuple>(t),
        make_index_sequence<tuple_size_v<remove_reference_t<Tuple>>>{}
    );
}

template <typename F, typename... BoundArgs> 
class Bind {
public:
    F f;
    tuple<BoundArgs...> bound;

    template <typename Fn, typename... Args, 
              typename = enable_if_t<!is_bind_v<Fn> && 
              !is_same_v<decay_t<Fn>, TupleConstructorTag>>>
    explicit Bind(Fn &&fn, Args&&... args) 
        : f(forward<Fn>(fn)), bound(forward<Args>(args)...) {}

    Bind(TupleConstructorTag, F fn, tuple<BoundArgs...> b) 
        : f(move(fn)), bound(move(b)) {}

    template <typename... Args>
    decltype(auto) operator()(Args&&... args) {
        auto merged = merge_args(bound, forward_as_tuple(forward<Args>(args)...));
        return apply_or_bind(f, move(merged));
    }
    
    template <typename... Args>
    // decltype(auto) operator()(Args&&... args) const {
    //     if constexpr (is_invocable_v<F, BoundArgs..., Args...>) {
    //         return apply([&](auto&&... b_args) -> decltype(auto) {
    //             return invoke(f, forward<decltype(b_args)>(b_args)..., forward<Args>(args)...);
    //         }, bound);
    //     } else {
    //         auto new_bound = tuple_cat(bound, make_tuple(forward<Args>(args)...));
    //         using NewBindType = Bind<F, BoundArgs..., decay_t<Args>...>;
    //         return NewBindType(TupleConstructorTag{}, f, move(new_bound));
    //     }
    // }
    decltype(auto) operator()(Args&&... args) const {
        auto merged = merge_args(bound, forward_as_tuple(forward<Args>(args)...));
        return apply_or_bind(f, move(merged));
    }
};

template <typename Fn, typename... Args> 
Bind(Fn&&, Args&&...) -> Bind<decay_t<Fn>, decay_t<Args>...>;

template <typename F, typename... Args> 
auto bind(F &&f, Args&&... args) {
    if constexpr (is_bind_v<F>) {
        if constexpr (sizeof...(Args) > 0) {
            return f(forward<Args>(args)...);
        } else {
            return f;
        }
    } else {
        // return Bind<decay_t<F>, decay_t<Args>...  >(
        //     forward<F>(f), 
        //     forward<Args>(args)...
        // );
        return Bind<decay_t<F>, decay_t<Args>...>(
            forward<F>(f), 
            forward<Args>(args)...
        );
    }
}