#include "engine/types.h"

#include <atomic>
#include <cstdint>
#include <algorithm>

namespace engine {
    // Helper functions declarations
    bool occursIn(const Term& term, const std::string& var);
    void composeSubstitution(Substitution& substitution, const std::string& var, const Term& term);
    bool unifyVarWith(const std::string& var, const Term& term, Substitution& substitution);
    bool checkAndSanitize(Clause& clause);

    // Term methods
    Term Term::applySubstitution(const Substitution& substitution) const {
        if (is_variable) {
            auto it = substitution.find(name);
            if (it != substitution.end()) {
                return it->second.applySubstitution(substitution); // Recursive application until constant
            }
        }

        return *this; // No substitution applied
    }

    bool Term::unifyWith(const Term& other, Substitution& substitution) const {
        Term t1 = this->applySubstitution(substitution);
        Term t2 = other.applySubstitution(substitution);

        if (t1.isVariable()) {
            return unifyVarWith(t1.getName(), t2, substitution);
        } else if (t2.isVariable()) {
            return unifyVarWith(t2.getName(), t1, substitution);
        } else { // Both are constants
            return t1 == t2;
        }

        return false; // This should never be reached
    }

    // Predicate methods
    bool Predicate::isComplementary(const Predicate& other) const {
        return name == other.name && is_negated != other.is_negated && terms.size() == other.terms.size();
    }

    Predicate Predicate::applySubstitution(const Substitution& substitution) const {
        std::vector<Term> new_terms;
        for (const auto& term : terms) {
            new_terms.push_back(term.applySubstitution(substitution));
        }

        return Predicate(name, new_terms, is_negated);
    }

    bool Predicate::unifyWith(const Predicate& other, Substitution& substitution) const {
        if (name != other.name || terms.size() != other.terms.size()) {
            return false; // Different predicate names or different number of terms
        }

        for (size_t i = 0; i < terms.size(); i++) {
            if (!terms[i].unifyWith(other.terms[i], substitution)) {
                return false; // Failed to unify terms
            }
        }

        return true; // Successfully unified all terms
    }

    std::string Predicate::toString() const {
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

    // Clause methods
    void Clause::addPredicate(const Predicate& predicate) {
        predicates.push_back(predicate);
    }

    Clause Clause::applySubstitution(const Substitution& substitution) const {
        std::vector<Predicate> new_predicates;
        for (const auto& predicate : predicates) {
            new_predicates.push_back(predicate.applySubstitution(substitution));
        }

        return Clause(new_predicates);
    }

    Clause Clause::standardizeApart() const {
        static std::atomic<std::int64_t> discriminator{0};
        const auto tag = discriminator.fetch_add(1, std::memory_order_relaxed);

        Substitution substitution;
        // int var_counter = 0;

        for (const auto& predicate : predicates) {
            for (const auto& term : predicate.getTerms()) {
                if (term.isVariable()) {
                    std::string var_name = term.getName();
                    if (substitution.find(var_name) == substitution.end()) {
                        std::string new_var_name = var_name + "_" + std::to_string(tag);
                        substitution[var_name] = Term(new_var_name, true);
                    }
                }
            }
        }

        // Apply the substitution to the clause
        return this->applySubstitution(substitution);
    }

    std::vector<Clause> Clause::resolveWith(const Clause& other) const {
        Clause c1 = this->standardizeApart();
        Clause c2 = other.standardizeApart();

        std::vector<Clause> resolvents;

        // Check if any pair of predicates are complementary
        for (const auto& pred1 : c1.getPredicates()) {
            for (const auto& pred2 : c2.getPredicates()) {

                // If they are complementary, attempt to unify
                if (pred1.isComplementary(pred2)) {
                    Substitution substitution;

                    if (pred1.unifyWith(pred2, substitution)) {
                        Clause resolvent({});

                        // Add all predicates from c1 except the resolved literal, applying the substitution
                        for (const auto& p : c1.getPredicates()) {
                            if (!(p == pred1)) {
                                Predicate new_pred = p.applySubstitution(substitution);
                                resolvent.addPredicate(new_pred);
                            }
                        }

                        // Add all predicates from c2 except the resolved literal, applying the substitution
                        for (const auto& p : c2.getPredicates()) {
                            if (!(p == pred2)) {
                                Predicate new_pred = p.applySubstitution(substitution);
                                resolvent.addPredicate(new_pred);
                            }
                        }

                        // Remove duplicates and check for tautologies
                        if (!checkAndSanitize(resolvent)) {
                            resolvents.push_back(resolvent);
                        }
                    }
                }
            }
        }

        return resolvents;
    }


    std::string Clause::toString() const {
        std::string result;
        for (size_t i = 0; i < predicates.size(); ++i) {
            result += predicates[i].toString();

            if (i < predicates.size() - 1) {
                result += " v ";
            }
        }
        
        return result;
    }


    // Helper functions
    /**
     * Check if variable `var` occurs in term `term`
     *
     * Basically if X -> P(X, ...) then unification fails
     */
    bool occursIn(const Term& term, const std::string& var) {
        if (term.isVariable()) {
            return term.getName() == var;
        }

        return false;
    }

    /**
     * Compose the substitution by applying the new mapping to all existing mappings
     * and then adding the new mapping.
     * 
     * Basically: for each (x -> t) in substitution, replace t with t[var -> term]
     */
    void composeSubstitution(Substitution& substitution, const std::string& var, const Term& term) {
        for (auto& [var_name, mapped_term] : substitution) {
            mapped_term = mapped_term.applySubstitution({ {var, term} });
        }

        substitution[var] = term;
    }

    /**
     * Unify a variable with a term, updating the substitution map.
     * If the variable is already mapped to a term, we need to unify the two terms.
     * If the term is a variable, we need to check if it is already mapped as well.
     * We also need to perform the occurs check to prevent infinite loops.
     */
    bool unifyVarWith(const std::string& var, const Term& term, Substitution& substitution) {
        auto it = substitution.find(var);
        if (it != substitution.end()) {
            return it->second.unifyWith(term, substitution);
        }

        if (term.isVariable()) {
            auto it2 = substitution.find(term.getName());
            if (it2 != substitution.end()) {
                auto variable_as_term = Term(var, true);
                return variable_as_term.unifyWith(it2->second, substitution);
            }
        }

        if (occursIn(term, var)) {
            return false; // Occurs check failed
        }

        composeSubstitution(substitution, var, term);
        return true;
    }

    /**
     * Sanitizes the clause by removing duplicates and
     * checks for tautologies (contrary predicates).
     */
    bool checkAndSanitize(Clause& clause) {
        // Build a temporary vector with duplicates removed; if we find a tautology, abort.
        std::vector<Predicate> tmp;

        for (const auto& predicate : clause.getPredicates()) {
            bool duplicate = false;

            for (const auto& existing : tmp) {
                // Tautology: P(args) and ~P(args) both present
                const bool complementary = predicate.isComplementary(existing);
                const bool same_args = (predicate.getTerms() == existing.getTerms());

                if (complementary && same_args) {
                    return true; // mark as tautological — caller will discard the whole clause
                }

                if (predicate == existing) {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate) tmp.push_back(predicate);
        }

        // Canonical order for stable set comparisons: by (is_negated, name, terms)
        std::sort(tmp.begin(), tmp.end(), [](const Predicate& a, const Predicate& b) {
            if (a.isNegated() != b.isNegated()) return a.isNegated() < b.isNegated();
            if (a.getName()    != b.getName())  return a.getName()    < b.getName();
            return a.getTerms() <  b.getTerms();
        });

        // Rebuild the clause in canonical form
        clause = Clause(tmp);
        return false; // not tautological
    }

}; // namespace engine