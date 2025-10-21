#include "engine/engine.h"

#include <iostream>

namespace engine {
    bool Engine::solveByResolution(const Predicate& query, bool verbose) {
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
            clauses.insert(clause);
        }
        
        // Add negated query with standardized variables
        clauses.insert(negated_query);
        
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

            // Try to resolve each pair of clauses
            for (auto it1 = clauses.begin(); it1 != clauses.end(); ++it1) {
                for (auto it2 = std::next(it1); it2 != clauses.end(); ++it2) {
                    const Clause& c1 = *it1;
                    const Clause& c2 = *it2;

                    std::vector<Clause> resolvents = c1.resolveWith(c2);

                    for (const auto& resolvent : resolvents) {
                        // If the resolvent is empty, we've derived a contradiction
                        if (resolvent.getPredicates().empty()) {
                            if (verbose) {
                                std::printf("Derived empty clause from:\n  %s\n  %s\n", c1.toString().c_str(), c2.toString().c_str());
                                std::printf("Empty clause derived. Query is entailed by the knowledge base.\n\n");

                                std::printf("Expanded knowledge base:\n");
                                for (const auto& clause : clauses) {
                                    std::printf("  %s\n", clause.toString().c_str());
                                }
                                std::cout << std::endl;
                            }

                            return true;
                        }

                        // If the resolvent is new, add it to the set of new clauses
                        if (clauses.find(resolvent) == clauses.end() && new_clauses.find(resolvent) == new_clauses.end()) {
                            new_clauses.insert(resolvent);
                            new_clause_added = true;

                            if (verbose) {
                                std::printf("New clause derived (%d): %s\n", clause_num++, resolvent.toString().c_str());
                            }
                        }
                    }
                }
            }

            for (auto &nc : new_clauses) {
                clauses.insert(nc);
            }
        } while (new_clause_added);

        return false;
    }
}