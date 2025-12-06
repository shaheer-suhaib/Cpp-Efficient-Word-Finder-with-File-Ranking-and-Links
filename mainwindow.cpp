#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "graph_queuries.h"
#include "graph_view.h"
#include "qmessagebox.h"

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <string>
#include <regex>
#include <QListWidgetItem>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <vector>

using std::chrono::duration_cast;
using namespace std;



class Cache {
    unordered_map<string, pair<int, vector<pair<int, int>>>> cache;
    list<string> access_list;
    unordered_map<string, list<string>::iterator> access_map;
    const int max_size = 5;

public:
    void insert(const string& word, const vector<pair<int, int>>& data) {
        // Check if the word is already in the cache
        auto it = cache.find(word);
        if (it != cache.end()) {
            it->second.first++;  // Increment the frequency count
            access_list.erase(access_map[word]);  // Move word to the front
            access_list.push_front(word);
            access_map[word] = access_list.begin();
            return;
        }

        // If the cache is full, remove the least frequently accessed entry
        if (cache.size() >= max_size) {
            string lru_word = access_list.back();
            cache.erase(lru_word);
            access_map.erase(lru_word);
            access_list.pop_back();
        }

        // Add the new word to the cache with frequency count 1
        cache[word] = make_pair(1, data);
        access_list.push_front(word);
        access_map[word] = access_list.begin();
    }

    vector<pair<int, int>> search(const string& word) {
        auto it = cache.find(word);
        if (it != cache.end()) {
            it->second.first++;  // Increment the frequency count
            access_list.erase(access_map[word]);  // Move word to the front
            access_list.push_front(word);
            access_map[word] = access_list.begin();
            cout << "   Found in cache " << endl;
            return it->second.second;  // Return the cached search results
        }
        cout << "   NOT Found in cache " << endl;
        return {};  // Return empty vector if word is not found in cache
    }
};



// Global cache instance
Cache cache;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ptrresult = new result(nullptr, this); // Pass `this` to `ResultWindow`
    ui->listWidget->setVisible(false);
    ui->textBrowser->setVisible(false);

    connect(ui->textBrowser, &QTextBrowser::anchorClicked, this, &MainWindow::handleAnchorClicked);
    connect(ui->lineEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    connect(ui->listWidget, &QListWidget::itemClicked, this, &MainWindow::  );
}

void MainWindow::onSearchTextChanged(const QString &text) {
    std::string prefix = text.toStdString();
    ui->listWidget->clear();

    if (prefix.empty()) {
        return;
    }

    std::vector<std::string> suggestions = tst.getSuggestions(prefix);

    for (const auto &suggestion : suggestions) {
        ui->listWidget->addItem(QString::fromStdString(suggestion));
    }

    ui->listWidget->setVisible(!suggestions.empty());
}

void MainWindow::onSuggestionClicked(QListWidgetItem *item) {
    ui->lineEdit->setText(item->text());
    ui->listWidget->setVisible(false);
}

void MainWindow::handleAnchorClicked(const QUrl &url) {
      ui->textBrowser->setVisible(false);
    ptrresult->setBrowser(url.toString().toStdString());
    ptrresult->show();
    this->hide();
}

void MainWindow::showResult(string word) {
    // First check if the word is in the cache
    vector<pair<int, int>> sorted_freq = cache.search(word);

    // If not in cache, search the TST and add to cache
    if (sorted_freq.empty()) {
        sorted_freq = tst.search(word);
        cache.insert(word, sorted_freq);
    }

    QString htmlContent;

    if (!sorted_freq.empty()) {
        htmlContent.append("<h2>Search Results:</h2><ul>");
        for (auto entry : sorted_freq) {
            int doc_id = entry.second;
            htmlContent.append(QString("<li><a href=\"https://%1.txt\">Document ID: %2 (Frequency: %3)</a></li>")
                                   .arg(doc_id).arg(doc_id).arg(entry.first));
        }
        htmlContent.append("</ul>");
    } else {
        htmlContent.append("<p>No results found for the search term.</p>");
    }

    ui->textBrowser->setHtml(htmlContent);
}

void MainWindow::explore(const string& name, unordered_map<string, bool>& is_explored, Graph& graph, const string& path) {
    queue<int> links;

    ifstream file(name);
    is_explored[name] = true;

    if (file.is_open()) {
        string line;
        string no = name.substr(path.length(), name.find(".txt") - path.length());
         cout << "                                      Opening File " << no << endl<<endl;

        int doc_id = stoi(no);
        file_hist.push_back(doc_id);               // history

        regex link_regex("<a[^>]*>([^<]+)<\/a>");

        smatch match;

        while (getline(file, line)) {
            istringstream iss(line);
            string word;
            while (iss >> word) {
                tst.insert(word, doc_id);
            }

            regex_search(line, match, link_regex);
            if (match.size() != 0) {
                string m = match[0];
                string url = "https://";
                string no = "";
                for (int i = 18; i < 50; i++) {
                    if (isdigit(m[i])) {
                        no = no + m[i];
                    } else {
                        break;
                    }
                }
                url = url + no;
                links.push(stoi(no));
                graph.addVertex(url);
                graph.addEdge("https://" + name.substr(path.length(), name.find(".txt") - path.length()), url);
                line = match.suffix().str();
            }
        }
             cout << "                                  FILE READING done for " << no << endl<<endl;
        file.close();
    } else {
        cout << "Unable to open file " << name << endl;
        return;
    }

    while (!links.empty()) {
        int url_id = links.front();
        links.pop();
        string next_file = path + to_string(url_id) + ".txt";

        if (!is_explored[next_file]) {
            cout << "    " << url_id << "\033[31m" << "  is not explored yet \n " << "\033[0m" << endl;
            explore(next_file, is_explored, graph, path);
        }else{
             cout << "\033[31m" << url_id<<"	   is explored \n " << "\033[0m" << endl;
        }
    }
}

void MainWindow::on_pushButton_clicked() {
      ui->textBrowser->setVisible(true);
    string user_input = ui->lineEdit->text().toStdString();
    QUrl qurl = QUrl::fromUserInput(QString::fromStdString(user_input));
    string path = "D:\\DE 44 CE 2022\\mySemData\\sem 4\\dsa\\project\\mySearchEngine\\data\\";

    if (user_input.rfind("https://", 0) == 0) {
        string id = user_input.substr(8);
        string name = path + id + ".txt";


        if (is_explored[name]) {
            handleAnchorClicked(qurl);
            return;
        }

        graph.addVertex(user_input);
        auto start = std::chrono::high_resolution_clock::now();
        explore(name, is_explored, graph, path);

        auto end = chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::ostringstream time;
        time << std::fixed << std::setprecision(8) << "Time taken by function: " << duration.count() << " seconds";
        ui->time_label->setText(QString::fromStdString(time.str()));
        handleAnchorClicked(qurl);
    } else {
        auto start = std::chrono::high_resolution_clock::now();
        showResult(user_input);
        auto end = chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::ostringstream time;
        time << std::fixed << std::setprecision(8) << "Time taken by function: " << duration.count() << " seconds";
        ui->time_label->setText(QString::fromStdString(time.str()));
    }
}

void MainWindow::on_actionQUIT_triggered() {
    QApplication::quit();
}

void show(string title, QString s) {
    QTextEdit *textEdit = new QTextEdit;
    textEdit->setPlainText(s);
    textEdit->setReadOnly(true);
    textEdit->setFixedSize(200, 200);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(textEdit);

    QWidget *widget = new QWidget;
    widget->setLayout(layout);
    widget->setWindowTitle(QString::fromStdString(title));
    widget->setAttribute(Qt::WA_DeleteOnClose);
    widget->show();
}

void MainWindow::on_actionShow_Explored_Files_triggered() {
    QString s;
    for (int i : file_hist) {
        s += QString::number(i) + "\n";
    }
    ::show("Explored Files", s);
}
vector<int> unexploredd;
void MainWindow::on_actionShow_Unexplored_Files_triggered() {

    if(unexploredd.size()==file_hist.size()-1 &&file_hist.size()!=0){

         ::show("unExplored Files", " NO data");
        return;
    }
    QString s;
    vector<int> copy = file_hist;
    sort(copy.begin(), copy.end());
    int j = 1;
    int i = 1;
    while (j <= file_hist.size()) {
        if (i != copy[j]) {
            s += QString::number(i) + "\n";
            i++;
        } else {
            j++;
            i++;
        }
    }
    for (int i = j; i < 40; i++) {
        unexploredd.push_back(i);
        s += QString::number(i) + "\n";
    }
    ::show("UnExplored Files", s);
}

void MainWindow::on_actionVisulaize_Graph_triggered() {
    Graph_view* graphView = new Graph_view(this, &graph);
    graphView->exec();
}

void MainWindow::on_actionAsk_Graph_Question_triggered() {
    Graph_queuries* g = new Graph_queuries(this, &graph);
    g->exec();
}


void MainWindow::on_actionDo_Explore_Remaining_triggered()
{        string path = "D:\\DE 44 CE 2022\\mySemData\\sem 4\\dsa\\project\\mySearchEngine\\data\\";

    for(auto file:unexploredd){


        file_hist.push_back(file);
        string name = path + to_string(file) + ".txt";


            if (is_explored[name]) {
            cout<<"  ............"<<file  <<" explored"<<endl;
               continue;
            }

            graph.addVertex("https://"+to_string(file));

            auto start = std::chrono::high_resolution_clock::now();
            cout<<"  ............>>"<<file  <<"going to explore "<<file<<endl;
            explore(name, is_explored, graph, path);

            auto end = chrono::high_resolution_clock::now();
            std::chrono::duration<double> duration = end - start;
            std::ostringstream time;
            time << std::fixed << std::setprecision(8) << "Time taken by function: " << duration.count() << " seconds";
            ui->time_label->setText(QString::fromStdString(time.str()));

    }

  //  unexploredd.clear();

}



MainWindow::~MainWindow() {
    delete ui;
    delete ptrresult;
}



