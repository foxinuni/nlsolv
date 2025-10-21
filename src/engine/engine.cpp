#include "engine/engine.h"

#include <iostream>

namespace engine {
    void Engine::solveByResolution(const Predicate& query, bool verbose) {
        if (verbose) {
            std::printf("Starting resolution for query: %s\n", query.toString().c_str());
        }

        // 1. The query is negated
        Clause negated_query({ Predicate(query.getName(), query.getTerms(), !query.isNegated()) });
        if (verbose) {
            std::printf("Negated Query: %s\n\n", negated_query.toString().c_str());
        }

        // 2. Add the negated query to the knowledge base
        std::set<Clause> clauses;
        int clause_num = 1;
        
        // Add existing clauses with standardized variables
        for (const auto& clause : knowledge_base) {
            clauses.insert(Clause(clause.getPredicates(), clause_num++));
        }
        
        // Add negated query with standardized variables
        clauses.insert(Clause(negated_query.getPredicates(), clause_num++));
        
        if (verbose) {
            std::printf("Initial Knowledge Base (with standardized variables):\n");
            for (const auto& clause : clauses) {
                std::printf("  %s\n", clause.toString().c_str());
            }
            std::cout << std::endl;
        }

        // 3. Resolution loop
        bool new_clause_added;
        do {
            new_clause_added = false;
            std::set<Clause> new_clauses;

            for (auto it1 = clauses.begin(); it1 != clauses.end(); ++it1) {
                for (auto it2 = std::next(it1); it2 != clauses.end(); ++it2) {
                    const Clause& clause1 = *it1;
                    const Clause& clause2 = *it2;

                    for (const auto& pred1 : clause1.getPredicates()) {
                        for (const auto& pred2 : clause2.getPredicates()) {
                            if (pred1.isComplementary(pred2)) {
                                Substitution substitution;
                                if (pred1.unifyWith(pred2, substitution)) {
                                    // Verbose: show which clauses and predicates are being resolved
                                    if (verbose) {
                                        std::printf("Resolving:\n  %s\nwith\n  %s\n on literals:\n  %s\n  %s\n",
                                            clause1.toString().c_str(),
                                            clause2.toString().c_str(),
                                            pred1.toString().c_str(),
                                            pred2.toString().c_str());
                                    }

                                    Clause resolvent({});
                                    
                                    // Add all predicates from clause1 except the resolved literal, applying the substitution
                                    for (const auto& p : clause1.getPredicates()) {
                                        if (!(p == pred1)) {
                                            Predicate new_pred = p;
                                            new_pred.applySubstitution(substitution);
                                            resolvent.addPredicate(new_pred);
                                        }
                                    }

                                    // Add all predicates from clause2 except the resolved literal, applying the substitution
                                    for (const auto& p : clause2.getPredicates()) {
                                        if (!(p == pred2)) {
                                            Predicate new_pred = p;
                                            new_pred.applySubstitution(substitution);
                                            resolvent.addPredicate(new_pred);
                                        }
                                    }

                                    // Remove trivial tautologies: if resolvent contains a predicate and its complement, skip it
                                    bool is_tautology = false;
                                    const auto& res_preds = resolvent.getPredicates();
                                    for (size_t i = 0; i < res_preds.size() && !is_tautology; ++i) {
                                        for (size_t j = i + 1; j < res_preds.size(); ++j) {
                                            if (res_preds[i].isComplementary(res_preds[j])) {
                                                is_tautology = true;
                                                break;
                                            }
                                        }
                                    }
                                    if (is_tautology) {
                                        if (verbose) {
                                            std::printf("Discarded tautological resolvent: %s\n", resolvent.toString().c_str());
                                        }
                                        continue;
                                    }

                                    // Optionally detect empty clause (contradiction)
                                    if (resolvent.getPredicates().empty()) {
                                        if (verbose) {
                                            std::printf("Derived empty clause. Query is entailed.\n");
                                        }
                                        return;
                                    }

                                    // Create a new clause with standardized variables
                                    Clause standardized_resolvent(resolvent.getPredicates(), clause_num++);
                                    
                                    // Avoid inserting duplicates
                                    if (new_clauses.find(standardized_resolvent) == new_clauses.end() &&
                                        clauses.find(standardized_resolvent) == clauses.end()) {
                                        new_clauses.insert(standardized_resolvent);
                                        new_clause_added = true;
                                        if (verbose) {
                                            std::printf("Derived new clause: %s\n", standardized_resolvent.toString().c_str());
                                        }
                                    }
                                } else {
                                    if (verbose) {
                                        std::printf("Failed to unify %s and %s\n", pred1.toString().c_str(), pred2.toString().c_str());
                                    }
                                }
                            }
                        }
                    }
                }
            }

            clauses.insert(new_clauses.begin(), new_clauses.end());
        } while (new_clause_added);
    }
}