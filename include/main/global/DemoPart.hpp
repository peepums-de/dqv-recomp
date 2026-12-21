#pragma once

// DQV: the base of the parts a system runs (main, 0x020555b0): the opening's
// scenes (overlay 4) and TownSystem's parts (ov001); four pure virtuals
struct DemoPart {
    DemoPart();
    ~DemoPart();
    virtual void initialize() = 0;
    virtual void terminate() = 0;
    virtual void execute() = 0;
    virtual void draw() = 0;
};
