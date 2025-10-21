#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <set>

namespace engine {
    using Substitution = std::map<std::string, std::string>;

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
        Term(const std::string& name, bool is_variable) : name(name), is_variable(is_variable) {}
        std::string getName() const { return name; }
        bool isVariable() const { return is_variable; }

        // Comparison operators (for use in maps and sets)
        bool operator<(const Term& other) const {
            return name < other.name || (name == other.name && is_variable < other.is_variable);
        }

        bool operator==(const Term& other) const {
            return name == other.name && is_variable == other.is_variable;
        }
    };

    class Predicate {
    private:
        std::string name;
        std::vector<Term> terms;
        bool is_negated;

    public:
        Predicate(const std::string& name, const std::vector<Term>& terms, bool is_negated)
            : name(name), terms(terms), is_negated(is_negated) {}
        
        std::string getName() const { return name; }
        const std::vector<Term>& getTerms() const { return terms; }
        bool isNegated() const { return is_negated; }

        bool isComplementary(const Predicate& other) const {
            return name == other.name && is_negated != other.is_negated && terms.size() == other.terms.size();
        }

        bool applySubstitution(const Substitution& substitution) {
            for (auto& term : terms) {
                if (term.isVariable()) {
                    std::string final_value = getSubstitutedValue(term.getName(), substitution);
                    if (final_value != term.getName()) {
                        term = Term(final_value, false);
                    }
                }
            }

            return true;
        }

        // Helper function to get the final value of a variable through substitution chain
        static std::string getSubstitutedValue(const std::string& var, const Substitution& subst) {
            auto it = subst.find(var);
            if (it == subst.end()) return var;
            
            // Follow substitution chain
            std::string current = it->second;
            std::set<std::string> seen;
            seen.insert(var);
            
            while (true) {
                it = subst.find(current);
                if (it == subst.end()) break;
                if (seen.count(it->second)) break; // Circular substitution detected
                current = it->second;
                seen.insert(current);
            }

            return current;
        }

        // Helper function to check if a variable occurs in a term (occur check)
        static bool occursIn(const std::string& var, const Term& term, const Substitution& subst) {
            if (!term.isVariable()) return var == term.getName();
            auto it = subst.find(term.getName());
            if (it == subst.end()) return var == term.getName();
            return var == it->second || occursIn(var, Term(it->second, false), subst);
        }

        bool unifyWith(const Predicate& other, Substitution& substitution) const {
            if (name != other.name || terms.size() != other.terms.size()) {
                return false;
            }

            for (size_t i = 0; i < terms.size(); ++i) {
                const Term& term1 = terms[i];
                const Term& term2 = other.terms[i];

                std::string val1 = term1.isVariable() ? getSubstitutedValue(term1.getName(), substitution) : term1.getName();
                std::string val2 = term2.isVariable() ? getSubstitutedValue(term2.getName(), substitution) : term2.getName();

                if (val1 != val2) {
                    // If both are constants and different, unification fails
                    if (!term1.isVariable() && !term2.isVariable()) {
                        return false;
                    }

                    // Decide which variable to substitute
                    const std::string& var = term1.isVariable() ? term1.getName() : term2.getName();
                    const std::string& val = term1.isVariable() ? val2 : val1;

                    // Perform occur check
                    if (term1.isVariable() && occursIn(term1.getName(), term2, substitution)) {
                        return false;
                    }
                    if (term2.isVariable() && occursIn(term2.getName(), term1, substitution)) {
                        return false;
                    }

                    substitution[var] = val;
                }
            }

            return true;
        }

        std::string toString() const {
            std::string result = is_negated ? "~" : "";
            result += name + "(";

            for (size_t i = 0; i < terms.size(); ++i) {
                result += terms[i].getName();
                if (i < terms.size() - 1) {
                    result += ", ";
                }
            }
            result += ")";

            return result;
        }
    
        // Comparison operators (for use in maps and sets)
        bool operator<(const Predicate& other) const {
            return name < other.name || (name == other.name && terms < other.terms);
        }

        bool operator==(const Predicate& other) const {
            return name == other.name && terms == other.terms && is_negated == other.is_negated;
        }
    };

    class Clause {
    private:
        std::vector<Predicate> predicates;

        // Helper function to standardize variables in a clause
        void standardizeVariables(int clause_num) {
            std::map<std::string, std::string> var_map;
            for (auto& pred : predicates) {
                std::vector<Term> terms = pred.getTerms();
                std::vector<Term> new_terms;
                for (const auto& term : terms) {
                    if (term.isVariable()) {
                        auto it = var_map.find(term.getName());
                        if (it == var_map.end()) {
                            std::string new_name = term.getName() + "_" + std::to_string(clause_num);
                            var_map[term.getName()] = new_name;
                            new_terms.push_back(Term(new_name, true));
                        } else {
                            new_terms.push_back(Term(it->second, true));
                        }
                    } else {
                        new_terms.push_back(term);
                    }
                }
                pred = Predicate(pred.getName(), new_terms, pred.isNegated());
            }
        }

    public:
        Clause(const std::vector<Predicate>& predicates, int clause_num = 0) 
            : predicates(predicates) {
            if (clause_num > 0) {
                standardizeVariables(clause_num);
            }
        }

        const std::vector<Predicate>& getPredicates() const { return predicates; }

        void addPredicate(const Predicate& predicate) {
            predicates.push_back(predicate);
        }

        std::string toString() const {
            std::string result;
            for (size_t i = 0; i < predicates.size(); ++i) {
                result += predicates[i].toString();
                if (i < predicates.size() - 1) {
                    result += " v ";
                }
            }
            
            return result;
        }

        // Comparison operators (for use in maps and sets)
        bool operator<(const Clause& other) const {
            return predicates < other.predicates;
        }

        bool operator==(const Clause& other) const {
            return predicates == other.predicates;
        }
    };
};
