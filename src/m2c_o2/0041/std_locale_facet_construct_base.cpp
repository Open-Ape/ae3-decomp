// std_locale_facet_construct_base (base-object copy) and std_locale_facet_construct (complete-object copy):
// std::locale::facet::facet(size_t) throw() of libstdc++ (GCC 3.2, generic locale model):
// stores the reference count and makes sure the "C" locale handle exists.
typedef int *__c_locale;
extern "C" const char D_00728B30[]; // "C"

namespace std {
class locale {
public:
    class facet {
        int _M_references;
    protected:
        static __c_locale _S_c_locale;
        explicit facet(unsigned int __refs = 0) throw();
        virtual ~facet();
        static void _S_create_c_locale(__c_locale &__cloc, const char *__s);
    };
};

locale::facet::facet(unsigned int __refs) throw() : _M_references(__refs)
{
    if (!_S_c_locale)
        _S_create_c_locale(_S_c_locale, D_00728B30);
}
}
