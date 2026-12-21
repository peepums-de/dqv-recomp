// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/riseup/BillboardItemResource.cpp, changed to DQV's
// DQV keeps 32 items; item icons are the ids below 1000, then gold, !, ?, numbers
// and DQV's exhibit mark (2000).
#pragma ipa file
#include "ov000/town/riseup/TownRiseup.hpp"

THUMB BillboardItemResource::BillboardItemResource()
{
}

THUMB BillboardItemResource::~BillboardItemResource()
{
}

THUMB void BillboardItemResource::initialize()
{
    maxStorage_ = 32;
    ResourceStorage::initialize();
}

THUMB void BillboardItemResource::terminate()
{
    ResourceStorage::terminate();
}

THUMB BillboardItem* BillboardItemResource::getResource(int id)
{
    return &m_item[ResourceStorage::getResource(id)];
}

THUMB int BillboardItemResource::loadResource(int id)
{
    int area = getEmptyArea();
    if (id < 1000) {
        m_item[area].setup("data/RISE/item.tex", id);
    } else {
        switch (id) {
        case 1000:
            m_item[area].setup("data/rise/gold.tex");
            break;
        case 1001:
            m_item[area].setup("data/rise/exclamation.tex");
            break;
        case 1002:
            m_item[area].setup("data/rise/question.tex");
            break;
        case 9999:
            m_item[area].setup("data/rise/number.tex");
            break;
        case 2000:
            m_item[area].setup("data/rise/exhibit.tex");
            break;
        }
    }
    return area;
}

THUMB void BillboardItemResource::releaseResource(int id)
{
    m_item[getResourceArea(id)].cleanup();
}
