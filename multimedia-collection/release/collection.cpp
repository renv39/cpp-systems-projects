#include <algorithm>
#include <stdexcept>
#include "collection.h"

namespace college
{
    Collection::Collection(const std::string& name) : m_name(name)
    {
    }

    Collection::~Collection()
    {
        for (auto item : m_items)
            delete item;
    }

    const std::string& Collection::name() const
    {
        return m_name;
    }

    size_t Collection::size() const
    {
        return m_items.size();
    }

    void Collection::setObserver(void (*observer)(const Collection&, const MediaItem&))
    {
        m_observer = observer;
    }

    Collection& Collection::operator+=(MediaItem* item)
    {
        // Check if item with same title already exists using STL algorithm any_of
        bool exists = std::any_of(m_items.begin(), m_items.end(),
            [item](const MediaItem* existing) {
                return existing->getTitle() == item->getTitle();
            });

        if (exists)
        {
            // Item already exists, delete the new one
            delete item;
        }
        else
        {
            // Add the new item
            m_items.push_back(item);
            
            // Call observer if registered
            if (m_observer)
                m_observer(*this, *item);
        }

        return *this;
    }

    MediaItem* Collection::operator[](size_t idx) const
    {
        if (idx >= m_items.size())
        {
            throw std::out_of_range("Bad index [" + std::to_string(idx) + 
                                    "]. Collection has [" + std::to_string(m_items.size()) + "] items.");
        }
        return m_items[idx];
    }

    MediaItem* Collection::operator[](const std::string& title) const
    {
        // Using STL algorithm - find_if to search for item by title
        auto it = std::find_if(m_items.begin(), m_items.end(),
            [&title](const MediaItem* item) {
                return item->getTitle() == title;
            });

        return (it != m_items.end()) ? *it : nullptr;
    }

    void Collection::removeQuotes()
    {
        // Using STL algorithm - for_each to process all items
        std::for_each(m_items.begin(), m_items.end(),
            [](MediaItem* item) {
                std::string title = item->getTitle();
                std::string summary = item->getSummary();

                // Remove quotes, spaces, \r, \n from both ends in one operation
                const std::string charsToRemove = "\" \r\n\t";
                
                // Process title
                size_t titleStart = title.find_first_not_of(charsToRemove);
                size_t titleEnd = title.find_last_not_of(charsToRemove);
                if (titleStart != std::string::npos && titleEnd != std::string::npos)
                    title = title.substr(titleStart, titleEnd - titleStart + 1);
                else
                    title.clear();
                
                // Process summary
                size_t summaryStart = summary.find_first_not_of(charsToRemove);
                size_t summaryEnd = summary.find_last_not_of(charsToRemove);
                if (summaryStart != std::string::npos && summaryEnd != std::string::npos)
                    summary = summary.substr(summaryStart, summaryEnd - summaryStart + 1);
                else
                    summary.clear();

                item->setTitle(title);
                item->setSummary(summary);
            });
    }

    void Collection::sort(const std::string& field)
    {
        // Using STL algorithm - std::sort
        if (field == "title")
        {
            std::sort(m_items.begin(), m_items.end(),
                [](const MediaItem* a, const MediaItem* b) {
                    return a->getTitle() < b->getTitle();
                });
        }
        else if (field == "year")
        {
            std::sort(m_items.begin(), m_items.end(),
                [](const MediaItem* a, const MediaItem* b) {
                    return a->getYear() < b->getYear();
                });
        }
    }

    std::ostream& operator<<(std::ostream& out, const Collection& col)
    {
        for (size_t i = 0; i < col.size(); ++i)
            out << *col[i];
        return out;
    }
}
