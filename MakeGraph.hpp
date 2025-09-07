#ifndef MAKW_GRAPH_HPP
#define MAKW_GRAPH_HPP

#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <tdzdd/util/Graph.hpp>


std::string getVertex(int i, int j) {
    std::ostringstream oss;
    oss << i << ":" << j;
    return oss.str();
}

tdzdd::Graph makeGridGraph(int n) {
    tdzdd::Graph graph;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j < n - 1) {
                graph.addEdge(getVertex(i, j), getVertex(i, j + 1));
            }
            if (i < n - 1) {
                graph.addEdge(getVertex(i, j), getVertex(i + 1, j));
            }
        }
    }
    graph.update();
    return graph;
}

tdzdd::Graph makeCompleteGraph(int n) {
    tdzdd::Graph graph;
    for (int i = 0; i<n-1; ++i){
        for (int j = i+1; j<n; ++j){
            graph.addEdge(std::to_string(i), std::to_string(j));
        }
    }
    graph.update();
    return graph;
}

// tdzdd::Graphオブジェクトを.dot形式でファイルに出力する関数
void exportGraphToDot(const tdzdd::Graph& graph, const std::string& filename) {
    std::ofstream ofs(filename);
    if (!ofs) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return;
    }

    // .dotファイルのヘッダー
    ofs << "graph G {" << std::endl;
    ofs << "  node [shape=circle];" << std::endl;

    // 辺の情報を書き出す
    // graph.edgeSize() で辺の数を取得
    for (int i = 0; i < graph.edgeSize(); ++i) {
        // graph.edgeInfo(i) でi番目の辺の情報を取得
        const tdzdd::Graph::EdgeInfo& edge = graph.edgeInfo(i);
        
        // "頂点1" -- "頂点2"; という形式で書き出す
        ofs << "  \"" << edge.v1 << "\" -- \"" << edge.v2 << "\";" << std::endl;
    }

    // .dotファイルのフッター
    ofs << "}" << std::endl;

    std::cout << "Graph data was written to " << filename << std::endl;
}


#endif // MAKW_GRAPH_HPP