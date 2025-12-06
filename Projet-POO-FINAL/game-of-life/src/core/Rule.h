        #ifndef RULE_H
        #define RULE_H

        namespace core {

        class Rule {
        public:
            virtual ~Rule() {}
            // Returns whether the cell will be alive in the next step
            virtual bool next(bool currentAlive, int aliveNeighbors) const = 0;
        };

        // A simple Conway's Game of Life rule implementation
        class ConwayRule : public Rule {
        public:
            bool next(bool currentAlive, int aliveNeighbors) const override {
                if (currentAlive) {
                    return (aliveNeighbors == 2 || aliveNeighbors == 3);
                } else {
                    return (aliveNeighbors == 3);
                }
            }
        };

        } // namespace core

        #endif // RULE_H