#include "dictionary.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <ostream>
#include "settings.h"

namespace college {
    std::ostream &operator<<(std::ostream &os, const PartOfSpeech p) {
        switch (p) {
            case PartOfSpeech::Unknown: return os << "unknown";
            case PartOfSpeech::Noun: return os << "noun";
            case PartOfSpeech::Pronoun: return os << "pronoun";
            case PartOfSpeech::Adjective: return os << "adjective";
            case PartOfSpeech::Adverb: return os << "adverb";
            case PartOfSpeech::Verb: return os << "verb";
            case PartOfSpeech::Preposition: return os << "preposition";
            case PartOfSpeech::Conjunction: return os << "conjunction";
            case PartOfSpeech::Interjection: return os << "interjection";
        }

        return os << "unknown";
    }

    Dictionary::Dictionary() = default;

    Dictionary::~Dictionary() {
        delete [] this->words;
    }

    Dictionary::Dictionary(const Dictionary &src) {
        *this = src;
    }

    Dictionary &Dictionary::operator=(const Dictionary &src) {
        if (this != &src) {
            delete [] this->words;
            this->words = nullptr;

            this->size = src.size;

            if (src.words) {
                this->words = new Word[src.size];

                for (size_t i = 0; i < src.size; i++) {
                    this->words[i] = src.words[i];
                }
            }
        }
        return *this;
    }

    Dictionary::Dictionary(Dictionary &&src) noexcept {
        *this = std::move(src);
    }

    Dictionary &Dictionary::operator=(Dictionary &&src) noexcept {
        if (this != &src) {
            delete [] this->words;
            this->words = nullptr;

            this->size = src.size;

            if (src.words) {
                this->words = src.words;
                src.words = nullptr;
                src.size = 0;
            }
        }
        return *this;
    }

    Dictionary::Dictionary(const char *filename) {
        std::ifstream f(filename);

        if (!f)
            return;

        std::string line;
        while (std::getline(f, line)) {
            this->size++;
        }

        f.clear();
        f.seekg(std::ios::beg);
        this->words = new Word[this->size];
        line.clear();
        int i = 0;
        while (std::getline(f, line)) {
            std::stringstream ss{line};
            std::string pos;
            std::getline(ss, this->words[i].m_word, ',');
            std::getline(ss, pos, ',');

            if (pos == "n." || pos == "n. pl.") {
                this->words[i].m_pos = PartOfSpeech::Noun;
            } else if (pos == "adv.") {
                this->words[i].m_pos = PartOfSpeech::Adverb;
            } else if (pos == "a.") {
                this->words[i].m_pos = PartOfSpeech::Adjective;
            } else if (pos == "v." || pos == "v. i." || pos == "v. t." || pos == "v. t. & i.") {
                this->words[i].m_pos = PartOfSpeech::Verb;
            } else if (pos == "prep.") {
                this->words[i].m_pos = PartOfSpeech::Preposition;
            } else if (pos == "pron.") {
                this->words[i].m_pos = PartOfSpeech::Pronoun;
            } else if (pos == "conj.") {
                this->words[i].m_pos = PartOfSpeech::Conjunction;
            } else if (pos == "inter.") {
                this->words[i].m_pos = PartOfSpeech::Interjection;
            } else {
                this->words[i].m_pos = PartOfSpeech::Unknown;
            }

            std::getline(ss, this->words[i].m_definition);
            i++;
        }
    }

    void Dictionary::searchWord(const char *word) {
        if (this->size <= 0) {
            std::cout << "Word '" << word << "' was not found in the dictionary." << std::endl;
            return;
        }

        bool found = false;
        int indent = 0;
        for (size_t i = 0; i < this->size; i++) {
            if (this->words[i].m_word != word) {
                continue;
            }

            if (!found) {
                std::cout << this->words[i].m_word << " -";
                indent = this->words[i].m_word.length();
                found = true;
            } else {
                std::cout << std::setw(indent) << " " << " -";
            }

            if (g_settings.m_verbose && this->words[i].m_pos != PartOfSpeech::Unknown) {
                std::cout << " (" << this->words[i].m_pos << ")";
            }

            std::cout << " " << this->words[i].m_definition << std::endl;

            if (!g_settings.m_show_all) { return; }
        }

        if (!found) {
            std::cout << "Word '" << word << "' was not found in the dictionary." << std::endl;
        }
    }
}
