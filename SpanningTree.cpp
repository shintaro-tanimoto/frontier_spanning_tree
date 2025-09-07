#include "SpanningTree.hpp"
#include "MakeGraph.hpp"

#include <tdzdd/DdStructure.hpp>
#include <iostream>

int main(){
    for (int n = 2; n<=10; ++n){
        tdzdd::Graph graph = makeCompleteGraph(n);
        FrontierSpanningTreeSpec spec(graph);
        FrontierManager fm(graph);
        tdzdd::DdStructure<2> dd(spec);
        std::cout << "n = " << n << ", # of spanning trees = "
                  << dd.zddCardinality() << std::endl;
    }
}