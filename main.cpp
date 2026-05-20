#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

// ═══════════════════════════════
//  LINKED LIST
// ═══════════════════════════════
struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

class LinkedList {
public:
    Node* head;
    LinkedList() : head(nullptr) {}

    void insertFront(int val) {
        Node* n = new Node(val);
        n->next = head;
        head = n;
    }

    void insertBack(int val) {
        Node* n = new Node(val);
        if (!head) { head = n; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }

    void deleteFront() {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    void deleteBack() {
        if (!head) return;
        if (!head->next) { delete head; head = nullptr; return; }
        Node* cur = head;
        while (cur->next->next) cur = cur->next;
        delete cur->next;
        cur->next = nullptr;
    }

    vector<int> toVector() {
        vector<int> v;
        Node* cur = head;
        while (cur) { v.push_back(cur->data); cur = cur->next; }
        return v;
    }

    ~LinkedList() { while (head) deleteFront(); }
};

// ═══════════════════════════════
//  HELPER: draw text
// ═══════════════════════════════
void drawText(sf::RenderWindow& win, sf::Font& font, const string& str,
    float x, float y, int size = 18, sf::Color color = sf::Color::White) {
    sf::Text text(str, font, size);
    text.setPosition(x, y);
    text.setFillColor(color);
    win.draw(text);
}

void drawRoundedRect(sf::RenderWindow& win, float x, float y, float w, float h,
    sf::Color fill, sf::Color outline) {
    sf::RectangleShape box(sf::Vector2f(w, h));
    box.setPosition(x, y);
    box.setFillColor(fill);
    box.setOutlineColor(outline);
    box.setOutlineThickness(2);
    win.draw(box);
}

// ═══════════════════════════════
//  DRAW LINKED LIST VISUALIZATION
// ═══════════════════════════════
void drawLinkedList(sf::RenderWindow& win, sf::Font& font, LinkedList& ll,
    float startY, string label) {
    vector<int> nodes = ll.toVector();
    float startX = 60, boxW = 80, boxH = 50, gap = 50;

    drawText(win, font, label, startX, startY - 35, 20, sf::Color::Cyan);

    if (nodes.empty()) {
        drawText(win, font, "[ Empty List ]", startX, startY, 18, sf::Color(180, 80, 80));
        return;
    }

    for (int i = 0; i < (int)nodes.size(); i++) {
        float x = startX + i * (boxW + gap);
        if (x + boxW > 1100) break; // dont overflow screen

        // Node box
        drawRoundedRect(win, x, startY, boxW, boxH,
            sf::Color(50, 100, 180), sf::Color(100, 180, 255));

        // Value
        drawText(win, font, to_string(nodes[i]), x + 25, startY + 12, 20, sf::Color::White);

        // Arrow line
        if (i < (int)nodes.size() - 1) {
            sf::RectangleShape line(sf::Vector2f(gap, 3));
            line.setPosition(x + boxW, startY + boxH / 2);
            line.setFillColor(sf::Color(255, 200, 0));
            win.draw(line);

            // Arrowhead
            sf::ConvexShape tip;
            tip.setPointCount(3);
            tip.setPoint(0, sf::Vector2f(0, -7));
            tip.setPoint(1, sf::Vector2f(0, 7));
            tip.setPoint(2, sf::Vector2f(12, 0));
            tip.setPosition(x + boxW + gap - 8, startY + boxH / 2);
            tip.setFillColor(sf::Color(255, 200, 0));
            win.draw(tip);
        }

        // NULL at end
        if (i == (int)nodes.size() - 1) {
            drawText(win, font, "-> NULL", x + boxW + 8, startY + 14, 15, sf::Color(220, 80, 80));
        }

        // HEAD label
        if (i == 0) {
            drawText(win, font, "HEAD", x + 22, startY - 22, 13, sf::Color(100, 255, 100));
        }
    }
}

// ═══════════════════════════════
//  SLIDES
// ═══════════════════════════════
struct Slide {
    string title;
    vector<string> lines;
    sf::Color titleColor;
};

vector<Slide> getSlides() {
    return {
        {
            "What is a Linked List?",
            {
                "A Linked List is a linear data structure.",
                "",
                "Unlike arrays, elements are NOT stored",
                "in contiguous memory locations.",
                "",
                "Each element is a NODE that contains:",
                "  -> Data (the value)",
                "  -> Pointer to the NEXT node",
                "",
                "The last node points to NULL."
            },
            sf::Color(100, 220, 255)
        },
        {
            "Structure of a Node",
            {
                "struct Node {",
                "    int data;      // stores value",
                "    Node* next;    // pointer to next node",
                "};",
                "",
                "Example:",
                "",
                "  [10] -> [20] -> [30] -> NULL",
                "",
                "HEAD points to the first node (10).",
                "30's next pointer is NULL (end of list)."
            },
            sf::Color(150, 255, 150)
        },
        {
            "Types of Linked Lists",
            {
                "1. Singly Linked List",
                "   Each node points to next only.",
                "   [10] -> [20] -> [30] -> NULL",
                "",
                "2. Doubly Linked List",
                "   Each node points to next AND previous.",
                "   NULL <- [10] <-> [20] <-> [30] -> NULL",
                "",
                "3. Circular Linked List",
                "   Last node points back to first node.",
                "   [10] -> [20] -> [30] -> back to [10]"
            },
            sf::Color(255, 200, 100)
        },
        {
            "Insert at Front - How it works",
            {
                "Step 1: Create a new node with value.",
                "",
                "Step 2: Set new node's next = HEAD.",
                "",
                "Step 3: Update HEAD = new node.",
                "",
                "Example: Insert 5 into [10]->[20]->[30]",
                "",
                "Result: [5]->[10]->[20]->[30]->NULL",
                "",
                "Time Complexity: O(1) - Very Fast!"
            },
            sf::Color(255, 150, 150)
        },
        {
            "Insert at Back - How it works",
            {
                "Step 1: Create a new node with value.",
                "",
                "Step 2: Traverse to the LAST node.",
                "        (keep going until next == NULL)",
                "",
                "Step 3: Set last node's next = new node.",
                "",
                "Example: Insert 40 into [10]->[20]->[30]",
                "",
                "Result: [10]->[20]->[30]->[40]->NULL",
                "",
                "Time Complexity: O(n) - Must traverse!"
            },
            sf::Color(200, 150, 255)
        },
        {
            "Delete from Front - How it works",
            {
                "Step 1: Save HEAD in a temp pointer.",
                "",
                "Step 2: Move HEAD = HEAD->next.",
                "",
                "Step 3: Delete the temp (old HEAD).",
                "",
                "Example: Delete from [10]->[20]->[30]",
                "",
                "Result: [20]->[30]->NULL",
                "",
                "Time Complexity: O(1) - Very Fast!",
                "",
                "Always check if list is empty first!"
            },
            sf::Color(100, 255, 200)
        },
        {
            "Linked List vs Array",
            {
                "ARRAY:",
                "  + Fast access by index O(1)",
                "  - Fixed size",
                "  - Insertion/deletion is slow O(n)",
                "",
                "LINKED LIST:",
                "  + Dynamic size (grows/shrinks easily)",
                "  + Fast insert/delete at front O(1)",
                "  - No index access, must traverse O(n)",
                "  - Extra memory for pointers",
                "",
                "Use LL when: frequent insert/delete needed."
            },
            sf::Color(255, 220, 100)
        }
    };
}

// ═══════════════════════════════
//  QUIZ
// ═══════════════════════════════
struct Question {
    string q;
    string options[4];
    int correct;
    string explanation;
};

vector<Question> getQuiz() {
    return {
        {
            "What does HEAD point to in a Linked List?",
            {"Last node", "First node", "Middle node", "NULL"},
            1,
            "HEAD always points to the FIRST node of the list."
        },
        {
            "Time complexity of inserting at FRONT of LL?",
            {"O(n)", "O(n^2)", "O(log n)", "O(1)"},
            3,
            "Insert at front only updates HEAD pointer - constant time O(1)!"
        },
        {
            "What does the last node's next pointer contain?",
            {"Address of HEAD", "NULL", "0", "Garbage value"},
            1,
            "The last node always points to NULL to mark end of list."
        },
        {
            "Which is TRUE about Linked Lists vs Arrays?",
            {"LL has faster index access", "Arrays are dynamic in size",
             "LL allows dynamic memory", "Arrays use pointers"},
            2,
            "Linked Lists grow/shrink dynamically unlike fixed-size arrays."
        },
        {
            "In a DOUBLY linked list, each node has:",
            {"One pointer", "Two pointers", "Three pointers", "No pointers"},
            1,
            "Doubly LL has next AND previous pointers in each node."
        },
        {
            "Deleting from front of LL has complexity:",
            {"O(n)", "O(log n)", "O(1)", "O(n^2)"},
            2,
            "Just move HEAD to next node - no traversal needed, O(1)!"
        },
        {
            "What is a Circular Linked List?",
            {"List with no nodes", "Last node points to first",
             "List stored in array", "List with one node"},
            1,
            "In circular LL, the last node's next points back to HEAD."
        }
    };
}

// ═══════════════════════════════
//  MAIN
// ═══════════════════════════════
int main() {
    sf::RenderWindow window(sf::VideoMode(1100, 700), "Linked List Learning Platform");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        return -1;
    }

    LinkedList ll;
    vector<Slide> slides = getSlides();
    vector<Question> quiz = getQuiz();

    // State
    int mode = 0; // 0=menu, 1=visualizer, 2=slides, 3=quiz
    int slideIndex = 0;
    int quizIndex = 0;
    int quizScore = 0;
    int selectedAnswer = -1;
    bool showResult = false;
    bool quizDone = false;
    string message = "";
    sf::Clock msgClock;
    bool showMsg = false;
    int inputVal = 0;
    bool hasInput = false;

    // Animation
    float animAlpha = 0;
    bool animating = false;
    sf::Clock animClock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::KeyPressed) {

                // ── MENU ──
                if (mode == 0) {
                    if (event.key.code == sf::Keyboard::Num1) { mode = 1; ll = LinkedList(); }
                    if (event.key.code == sf::Keyboard::Num2) { mode = 2; slideIndex = 0; }
                    if (event.key.code == sf::Keyboard::Num3) {
                        mode = 3; quizIndex = 0; quizScore = 0;
                        selectedAnswer = -1; showResult = false; quizDone = false;
                    }
                    if (event.key.code == sf::Keyboard::Escape) window.close();
                }

                // ── VISUALIZER ──
                else if (mode == 1) {
                    if (event.key.code == sf::Keyboard::Escape) mode = 0;

                    // Generate random value 1-99
                    int val = rand() % 99 + 1;

                    if (event.key.code == sf::Keyboard::Q) {
                        ll.insertFront(val);
                        message = "Inserted " + to_string(val) + " at FRONT";
                        showMsg = true; msgClock.restart();
                    }
                    if (event.key.code == sf::Keyboard::W) {
                        ll.insertBack(val);
                        message = "Inserted " + to_string(val) + " at BACK";
                        showMsg = true; msgClock.restart();
                    }
                    if (event.key.code == sf::Keyboard::A) {
                        ll.deleteFront();
                        message = "Deleted from FRONT";
                        showMsg = true; msgClock.restart();
                    }
                    if (event.key.code == sf::Keyboard::S) {
                        ll.deleteBack();
                        message = "Deleted from BACK";
                        showMsg = true; msgClock.restart();
                    }
                }

                // ── SLIDES ──
                else if (mode == 2) {
                    if (event.key.code == sf::Keyboard::Right && slideIndex < (int)slides.size() - 1)
                        slideIndex++;
                    if (event.key.code == sf::Keyboard::Left && slideIndex > 0)
                        slideIndex--;
                    if (event.key.code == sf::Keyboard::Escape) mode = 0;
                }

                // ── QUIZ ──
                else if (mode == 3) {
                    if (quizDone) {
                        if (event.key.code == sf::Keyboard::Escape) mode = 0;
                        if (event.key.code == sf::Keyboard::R) {
                            quizIndex = 0; quizScore = 0;
                            selectedAnswer = -1; showResult = false; quizDone = false;
                        }
                    }
                    else if (showResult) {
                        if (event.key.code == sf::Keyboard::Space) {
                            quizIndex++;
                            selectedAnswer = -1;
                            showResult = false;
                            if (quizIndex >= (int)quiz.size()) quizDone = true;
                        }
                    }
                    else {
                        if (event.key.code == sf::Keyboard::Num1) selectedAnswer = 0;
                        if (event.key.code == sf::Keyboard::Num2) selectedAnswer = 1;
                        if (event.key.code == sf::Keyboard::Num3) selectedAnswer = 2;
                        if (event.key.code == sf::Keyboard::Num4) selectedAnswer = 3;

                        if (selectedAnswer != -1) {
                            if (selectedAnswer == quiz[quizIndex].correct)
                                quizScore++;
                            showResult = true;
                        }
                    }
                    if (event.key.code == sf::Keyboard::Escape && !quizDone) mode = 0;
                }
            }
        }

        window.clear(sf::Color(15, 15, 30));

        // ════════════════════════════
        //  MENU SCREEN
        // ════════════════════════════
        if (mode == 0) {
            // Title
            drawText(window, font, "LINKED LIST LEARNING PLATFORM",
                200, 60, 32, sf::Color(100, 220, 255));

            // Divider
            sf::RectangleShape div(sf::Vector2f(700, 2));
            div.setPosition(200, 110);
            div.setFillColor(sf::Color(60, 60, 100));
            window.draw(div);

            // Menu cards
            auto drawCard = [&](float y, string num, string title, string desc, sf::Color col) {
                drawRoundedRect(window, 200, y, 700, 100,
                    sf::Color(25, 25, 50), col);
                drawText(window, font, num, 230, y + 28, 36, col);
                drawText(window, font, title, 290, y + 18, 24, sf::Color::White);
                drawText(window, font, desc, 290, y + 52, 15, sf::Color(160, 160, 160));
            };

            drawCard(150, "1", "Visualizer",
                "Insert & delete nodes, watch the list update live",
                sf::Color(100, 180, 255));
            drawCard(280, "2", "Tutorial Slides",
                "Learn how linked lists work step by step",
                sf::Color(100, 255, 150));
            drawCard(410, "3", "Take the Quiz",
                "Test your knowledge with 7 questions",
                sf::Color(255, 180, 80));

            drawText(window, font, "Press ESC to exit",
                430, 560, 16, sf::Color(80, 80, 100));
        }

        // ════════════════════════════
        //  VISUALIZER SCREEN
        // ════════════════════════════
        else if (mode == 1) {
            // Header
            drawRoundedRect(window, 0, 0, 1100, 55,
                sf::Color(20, 20, 45), sf::Color(40, 40, 80));
            drawText(window, font, "LINKED LIST VISUALIZER", 20, 14, 22, sf::Color(100, 220, 255));
            drawText(window, font, "ESC = Menu", 950, 18, 15, sf::Color(120, 120, 140));

            // Controls panel
            drawRoundedRect(window, 20, 70, 1060, 55,
                sf::Color(20, 30, 50), sf::Color(40, 60, 100));
            drawText(window, font, "Q: Insert Front", 40, 83, 15, sf::Color(100, 255, 150));
            drawText(window, font, "W: Insert Back", 220, 83, 15, sf::Color(100, 200, 255));
            drawText(window, font, "A: Delete Front", 400, 83, 15, sf::Color(255, 150, 100));
            drawText(window, font, "S: Delete Back", 590, 83, 15, sf::Color(255, 100, 150));
            drawText(window, font, "(random values added)", 780, 83, 14, sf::Color(100, 100, 120));

            // List visualization
            drawLinkedList(window, font, ll, 200, "Your Linked List:");

            // Node count info
            vector<int> nodes = ll.toVector();
            string info = "Nodes: " + to_string(nodes.size());
            drawText(window, font, info, 40, 310, 17, sf::Color(180, 180, 200));

            // Step by step explanation panel
            drawRoundedRect(window, 20, 350, 1060, 300,
                sf::Color(18, 22, 45), sf::Color(40, 50, 90));
            drawText(window, font, "How Linked List Memory Works:", 40, 365, 18, sf::Color::Cyan);

            vector<string> explanation = {
                "Each box above is a NODE stored somewhere in memory.",
                "The arrow (->) represents the 'next' POINTER inside each node.",
                "HEAD is a special pointer that always tracks the FIRST node.",
                "When you Insert Front: new node's next = old HEAD, then HEAD = new node.",
                "When you Delete Front: HEAD moves to HEAD->next, old node is freed.",
                "NULL at the end means no more nodes - end of the list."
            };
            for (int i = 0; i < (int)explanation.size(); i++)
                drawText(window, font, "  " + explanation[i],
                    40, 400 + i * 38, 15, sf::Color(180, 190, 210));

            // Message popup
            if (showMsg && msgClock.getElapsedTime().asSeconds() < 2.0f) {
                drawRoundedRect(window, 350, 140, 400, 40,
                    sf::Color(30, 80, 30), sf::Color(80, 200, 80));
                drawText(window, font, message, 370, 150, 16, sf::Color(150, 255, 150));
            }
        }

        // ════════════════════════════
        //  SLIDES SCREEN
        // ════════════════════════════
        else if (mode == 2) {
            Slide& s = slides[slideIndex];

            // Header
            drawRoundedRect(window, 0, 0, 1100, 55,
                sf::Color(20, 20, 45), sf::Color(40, 40, 80));
            drawText(window, font, "TUTORIAL  |  Slide " +
                to_string(slideIndex + 1) + " of " + to_string(slides.size()),
                20, 14, 20, sf::Color(180, 180, 200));
            drawText(window, font, "ESC = Menu", 950, 18, 15, sf::Color(120, 120, 140));

            // Progress bar
            float progress = (float)(slideIndex + 1) / slides.size();
            sf::RectangleShape bar(sf::Vector2f(1100 * progress, 5));
            bar.setPosition(0, 55);
            bar.setFillColor(s.titleColor);
            window.draw(bar);

            // Slide card
            drawRoundedRect(window, 60, 90, 980, 530,
                sf::Color(20, 22, 45), sf::Color(50, 55, 100));

            // Title
            drawText(window, font, s.title, 100, 115, 26, s.titleColor);

            sf::RectangleShape tdiv(sf::Vector2f(880, 2));
            tdiv.setPosition(100, 155);
            tdiv.setFillColor(sf::Color(50, 55, 90));
            window.draw(tdiv);

            // Content lines
            for (int i = 0; i < (int)s.lines.size(); i++) {
                sf::Color lineColor = sf::Color(200, 205, 220);
                // Code lines
                if (!s.lines[i].empty() && s.lines[i][0] == ' ' && s.lines[i].size() > 2)
                    lineColor = sf::Color(150, 220, 150);
                // Highlight lines starting with numbers
                if (!s.lines[i].empty() && isdigit(s.lines[i][0]))
                    lineColor = sf::Color(255, 210, 100);

                drawText(window, font, s.lines[i], 110, 175 + i * 33, 17, lineColor);
            }

            // Navigation
            drawText(window, font, slideIndex > 0 ? "<-- LEFT arrow" : "",
                100, 640, 15, sf::Color(100, 150, 200));
            drawText(window, font,
                slideIndex < (int)slides.size() - 1 ? "RIGHT arrow -->" : "[ Last Slide ]",
                820, 640, 15, sf::Color(100, 150, 200));
        }

        // ════════════════════════════
        //  QUIZ SCREEN
        // ════════════════════════════
        else if (mode == 3) {
            // Header
            drawRoundedRect(window, 0, 0, 1100, 55,
                sf::Color(20, 20, 45), sf::Color(40, 40, 80));
            drawText(window, font, "LINKED LIST QUIZ", 20, 14, 22, sf::Color(255, 180, 80));
            if (!quizDone)
                drawText(window, font,
                    "Score: " + to_string(quizScore) + " | Q " +
                    to_string(quizIndex + 1) + "/" + to_string(quiz.size()),
                    800, 16, 17, sf::Color(200, 200, 200));

            if (quizDone) {
                // Results screen
                drawRoundedRect(window, 150, 100, 800, 450,
                    sf::Color(20, 25, 50), sf::Color(60, 65, 120));

                string grade;
                sf::Color gradeColor;
                if (quizScore >= 6) { grade = "Excellent!"; gradeColor = sf::Color(100, 255, 150); }
                else if (quizScore >= 4) { grade = "Good Job!"; gradeColor = sf::Color(255, 220, 80); }
                else { grade = "Keep Practicing!"; gradeColor = sf::Color(255, 120, 100); }

                drawText(window, font, "Quiz Complete!", 380, 130, 28, sf::Color::White);
                drawText(window, font, grade, 420, 185, 26, gradeColor);

                drawText(window, font,
                    "Your Score: " + to_string(quizScore) + " / " + to_string(quiz.size()),
                    350, 260, 30, sf::Color(100, 200, 255));

                // Score bar
                float scoreW = 600 * ((float)quizScore / quiz.size());
                drawRoundedRect(window, 250, 320, 600, 30,
                    sf::Color(30, 30, 60), sf::Color(60, 60, 100));
                sf::RectangleShape scoreFill(sf::Vector2f(scoreW, 30));
                scoreFill.setPosition(250, 320);
                scoreFill.setFillColor(gradeColor);
                window.draw(scoreFill);

                drawText(window, font, "R = Retry Quiz", 380, 400, 18, sf::Color(180, 180, 200));
                drawText(window, font, "ESC = Back to Menu", 360, 440, 18, sf::Color(180, 180, 200));
            }
            else {
                Question& q = quiz[quizIndex];

                // Question box
                drawRoundedRect(window, 40, 75, 1020, 90,
                    sf::Color(22, 28, 55), sf::Color(60, 80, 140));
                drawText(window, font,
                    "Q" + to_string(quizIndex + 1) + ": " + q.q,
                    65, 95, 20, sf::Color(220, 225, 255));

                // Options
                sf::Color optColors[4] = {
                    sf::Color(255,100,100),
                    sf::Color(100,200,255),
                    sf::Color(100,255,150),
                    sf::Color(255,200,80)
                };
                string labels[4] = {"1", "2", "3", "4"};

                for (int i = 0; i < 4; i++) {
                    float oy = 195 + i * 90;
                    sf::Color bg = sf::Color(22, 28, 55);
                    sf::Color border = sf::Color(50, 60, 100);

                    if (showResult) {
                        if (i == q.correct) {
                            bg = sf::Color(20, 60, 20);
                            border = sf::Color(80, 200, 80);
                        }
                        else if (i == selectedAnswer && selectedAnswer != q.correct) {
                            bg = sf::Color(60, 20, 20);
                            border = sf::Color(200, 80, 80);
                        }
                    }
                    else if (i == selectedAnswer) {
                        bg = sf::Color(30, 40, 80);
                        border = optColors[i];
                    }

                    drawRoundedRect(window, 60, oy, 980, 72, bg, border);
                    drawText(window, font, labels[i] + ".  " + q.options[i],
                        100, oy + 22, 19, showResult ?
                        (i == q.correct ? sf::Color(100, 255, 100) :
                            (i == selectedAnswer ? sf::Color(255, 100, 100) :
                                sf::Color(160, 160, 180))) :
                        sf::Color::White);
                }

                // Result feedback
                if (showResult) {
                    bool correct = (selectedAnswer == q.correct);
                    sf::Color feedColor = correct ? sf::Color(80, 200, 80) : sf::Color(200, 80, 80);
                    string feedText = correct ? "Correct!" : "Wrong!";

                    drawRoundedRect(window, 40, 570, 1020, 95,
                        sf::Color(18, 22, 40), feedColor);
                    drawText(window, font, feedText + "  " + q.explanation,
                        65, 585, 16, sf::Color::White);
                    drawText(window, font, "SPACE = Next Question",
                        430, 620, 15, sf::Color(200, 200, 220));
                }
                else {
                    drawText(window, font, "Press 1, 2, 3 or 4 to answer",
                        380, 600, 16, sf::Color(100, 100, 130));
                }

                // Progress bar
                float progress = (float)(quizIndex) / quiz.size();
                sf::RectangleShape pbar(sf::Vector2f(1100 * progress, 4));
                pbar.setPosition(0, 696);
                pbar.setFillColor(sf::Color(255, 180, 80));
                window.draw(pbar);
            }
        }

        window.display();
    }
    return 0;
}