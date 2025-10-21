#pragma once

#include "engine/types.h"

#include <set>

namespace engine {
    class Engine {
    private:
        std::set<Clause> knowledge_base;

    public:
        void addClause(const Clause& clause) {
            knowledge_base.insert(clause);
        }

        const std::set<Clause>& getKnowledgeBase() const {
            return knowledge_base;
        }

        void clearKnowledgeBase() {
            knowledge_base.clear();
        }

        bool solveByResolution(const Predicate& query, bool verbose = false);
    };
}