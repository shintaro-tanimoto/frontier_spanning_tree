#ifndef SPANNINGTREE_HPP
#define SPANNINGTREE_HPP

#include <tdzdd/DdSpec.hpp>
#include <tdzdd/util/Graph.hpp>
#include <frontier_basic_tdzdd/FrontierManager.hpp>
#include <vector>
#include <algorithm>

class mate{
public:
    short parent;//unionfindの親
    short rank;//unionfindの親が持つ子の深さ
    short selected_edge_count;//選択された辺の数 mate[0]だけつかう
};

class FrontierSpanningTreeSpec 
    : public tdzdd::PodArrayDdSpec<FrontierSpanningTreeSpec, mate, 2>{
private:
    const tdzdd::Graph& graph_;
    const short n_;//頂点の数
    const int m_;//辺の数
    const FrontierManager fm_;

    void initializeMate(mate* mate) const {
        for(int i=0; i<fm_.getMaxFrontierSize(); ++i){
            mate[i].parent = i;
            mate[i].rank = 0;
            mate[i].selected_edge_count = 0;
        }
    }

    //頂点vの親をpに更新
    void setParent(mate* mate, short v, short p) const {
        mate[v].parent = p;
    }

    //unionfindで親を探す経路圧縮済み
    short getParent(mate* mate, short v) const {
        if(mate[v].parent != v){
            mate[v].parent = getParent(mate, mate[v].parent);
        }
        return mate[v].parent;
    }

    bool isSameParent(mate* mate, short v1, short v2) const {
        return getParent(mate, v1) == getParent(mate, v2);
    }

    //unionfindのmerge rank by union済み
    void mergeParent(mate* mate, short v1, short v2) const {
        short p1 = getParent(mate, v1);
        short p2 = getParent(mate, v2);

        assert(p1 != p2);

        if(mate[p1].rank == mate[p2].rank){
            setParent(mate, p2, p1);
            mate[p1].rank++;
        }else if(mate[p1].rank > mate[p2].rank){
            setParent(mate, p2, p1);
        }else{
            setParent(mate, p1, p2);
        }
    }
        

public:
    FrontierSpanningTreeSpec(const tdzdd::Graph& graph):
        graph_(graph),
        n_(static_cast<short>(graph_.vertexSize())),
        m_(graph_.edgeSize()),
        fm_(graph_)
        

    //コンストラクタ
    {
        if (graph_.vertexSize() > SHRT_MAX){
            std::cerr <<"The number of vertices should be at most"<< SHRT_MAX << std::endl;
            exit(1);
        }
        setArraySize(fm_.getMaxFrontierSize());
    }

    int getRoot(mate* mate) const {
        initializeMate(mate);
        return m_;
    }
    
    int getChild(mate* mate, int level, int value) const {
        assert(1 <= level && level <= m_);

        const int edge_index = m_ - level;
        const tdzdd::Graph::EdgeInfo& edge = graph_.edgeInfo(edge_index);

        const std::vector<int>& frontier_vs = fm_.getFrontierVs(edge_index);

        if(value == 1){
            if(isSameParent(mate, edge.v1, edge.v2)){
                return 0;
            }
            mergeParent(mate, edge.v1, edge.v2);
            mate[0].selected_edge_count++;
        }else{
            //残りの辺数が選択済みの辺数を合わせてもn-1に届かない場合は枝刈り
            if(mate[0].selected_edge_count + (level - 1) < n_ - 1){
                return 0;
            }
        }

        const std::vector<int>& leaving_vs = fm_.getLeavingVs(edge_index);
        for(size_t i=0; i<leaving_vs.size(); ++i){
            short v = leaving_vs[i];

            bool parent_found = false;
            for(size_t j=0; j<frontier_vs.size(); ++j){
                short w = frontier_vs[j];

                if(v==w) continue;

                bool is_already_left = false;
                for(size_t k=0; k<i; ++k){
                    if(w == leaving_vs[k]){
                        is_already_left = true;
                        break;
                    }
                }
                if(is_already_left) continue;

                if (isSameParent(mate, v, w)){
                    parent_found = true;
                    break;
                }
            }
            if(!parent_found && mate[0].selected_edge_count < n_ - 1){
                return 0;
            }
        }
        if(level == 1){
            if(mate[0].selected_edge_count != n_ - 1){
                return 0;
            }else{
                return -1;
            }
        }
        assert(level > 1);
        return level -1;
    }
};

#endif // SPANNINGTREE_HPP