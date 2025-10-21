#pragma once

#include <string>
#include <vector>
#include <map>

namespace engine {
    class Term;
    using Substitution = std::map<std::string, Term>;

    /**
     * A term is an atom which can be either a literal or a variable.
     * Example:
     * - padre(Juan, Maria) Juan y Maria are literals (constants)
     * - padre(X, Y) X and Y are variables (placeholders)
     * 
     * In this implementation, all literals start with an uppercase. Variables are identified by a singular character name.
     */
    class Term {
    private:
        std::string name;
        bool is_variable;
    public:
        Term() : name("_"), is_variable(false) {}
        Term(const std::string& name, bool is_variable) : name(name), is_variable(is_variable) {}

        // Copy constructor
        Term(const Term& other) : name(other.name), is_variable(other.is_variable) {}

        // Assignment operator
        Term& operator=(const Term& other) {
            if (this != &other) {
                name = other.name;
                is_variable = other.is_variable;
            }
            return *this;
        }

        // Inline getters
        inline std::string getName() const { return name; }
        inline bool isVariable() const { return is_variable; }

        // Comparison operators (for use in maps and sets)
        bool operator<(const Term& other) const {
            return name < other.name || (name == other.name && is_variable < other.is_variable);
        }

        bool operator==(const Term& other) const {
            return name == other.name && is_variable == other.is_variable;
        }
    public:
        Term applySubstitution(const Substitution& substitution) const;
        bool unifyWith(const Term& other, Substitution& substitution) const;
    };

    /**
     * A predicate is a logical statement that can be either negated or not.
     * Example:
     * - padre(Juan, Maria) is a non-negated predicate
     * - ~padre(X, Y) is a negated predicate
     */
    class Predicate {
    private:
        std::string name;
        std::vector<Term> terms;
        bool is_negated;

    public:
        Predicate(const std::string& name, const std::vector<Term>& terms, bool is_negated)
            : name(name), terms(terms), is_negated(is_negated) {}
        
        // Inline getters
        inline std::string getName() const { return name; }
        inline const std::vector<Term>& getTerms() const { return terms; }
        inline bool isNegated() const { return is_negated; }

        // Comparison operators (for use in maps and sets)
        bool operator<(const Predicate& other) const {
            if (is_negated != other.is_negated) return is_negated < other.is_negated;
            if (name != other.name) return name < other.name;
            return terms < other.terms;
        }

        bool operator==(const Predicate& other) const {
            return name == other.name && terms == other.terms && is_negated == other.is_negated;
        }
    public:
        bool isComplementary(const Predicate& other) const;
        Predicate applySubstitution(const Substitution& substitution) const;
        bool unifyWith(const Predicate& other, Substitution& substitution) const;
        std::string toString() const;
    };

    /**
     * A clause is a disjunction of predicates.
     * Example:
     * - padre(Juan, Maria) v ~madre(Maria, Ana)
     */
    class Clause {
    private:
        std::vector<Predicate> predicates;

    public:
        Clause(const std::vector<Predicate>& predicates) : predicates(predicates) {}

        // Inline getters
        inline const std::vector<Predicate>& getPredicates() const { return predicates; }

        // Comparison operators (for use in maps and sets)
        bool operator<(const Clause& other) const {
            return predicates < other.predicates;
        }

        bool operator==(const Clause& other) const {
            return predicates == other.predicates;
        }
    public:
        void addPredicate(const Predicate& predicate);
        Clause applySubstitution(const Substitution& substitution) const;
        Clause standardizeApart() const;
        std::vector<Clause> resolveWith(const Clause& other) const;
        std::string toString() const;   
    };
};
