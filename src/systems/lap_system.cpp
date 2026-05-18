#include "lap_system.hpp"

#include <cassert>
#include <cmath>

#include <tasy_engine.hpp>
#include <hamilton/tasy_spatial.hpp>
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_acceleration.hpp>
#include "../game_manager.hpp"

#include "components/game_components.hpp"
#include <tasy_game_api.hpp>


namespace sky 
{
    struct race_data
    {
        tasy::entity e;
        float progress;
    };

    void lap_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        //Cogemos los waypoints del lua y los ordenamos
        std::vector<std::pair<int, tasy::vec3_f32>> temp;

        for (auto [e, pos, tag] :
            engine.iter_leading<tasy::position, waypoint_tag>())
        {
            temp.push_back({ tag.index, pos.pos });
        }

        std::sort(temp.begin(), temp.end(),
            [](auto& a, auto& b)
            {
                return a.first < b.first;
            });

        for (auto& p : temp)
        {
            way_points.push_back(p.second);
        }

        (void)engine;
    }

    void lap_system::update(float delta_time)
    {
        (void)delta_time;
    }

    void lap_system::fixed_update(float fixed_delta_time)
    {
        update_ranking();
        (void)fixed_delta_time;
    }

    float lap_system::calculate_progress(int current_point, int lap, tasy::vec3_f32 position)
    {
        size_t numPoints = way_points.size();
        if (numPoints == 0) return 0.0f;

        // way_points actual y siguiente
        tasy::vec3_f32 wpA = way_points[current_point];
        tasy::vec3_f32 wpB = way_points[(current_point + 1) % numPoints];

        // Segmento del circuito
        tasy::vec3_f32 segment = wpB - wpA;
        //float segment_length =  segment.dot(segment);
        //if (segment_length < 0.0001f) return static_cast<float>(lap * numPoints + current_point);

        tasy::vec3_f32 toPlayer = position - wpA;

        // Proyeccion de cuanto has avanzado en el tramo - LO DE LOS VECTORES ES UNA MIERDA...
        //float t = toPlayer.dot(segment) / segment_length;
        float dist_to_a = (wpA - position).norm();
        float dist_to_b = (wpB - position).norm();
        float percentage = (dist_to_a) / (dist_to_a + dist_to_b);

        // Clamp para evitar valores raros
        //t = std::clamp(t, 0.0f, 1.0f);

        // Progreso total
        float progress = lap * numPoints + current_point + percentage;
        std::cout << "lap: " << lap << "numPoints: " << numPoints << "current: " << current_point <<"percentage:" <<percentage << '\n';

        return progress;
    }

    void lap_system::update_ranking()
    {
        auto gm = game_manager::get_game_manager();
        tasy::engine& engine = tasy::engine::get_engine();

        if (way_points.empty()) return;

        std::vector<race_data> racers;

        for (auto [e, pos, race] :
            engine.iter<const tasy::position&, race_progress&>())
        {
            float progress = calculate_progress(
                race.current_point,
                race.lap,
                pos.pos
            );
            race.progress = progress;
            //tasy::log("progress:"+std::to_string(race.progress));
            racers.push_back({ e, race.progress });

            // --- TARGET (DEPRECATED) ---
            //tasy::vec3_f32 target = way_points[race.current_point];
            //tasy::vec3_f32 toTarget = target - pos.pos;
            //toTarget.y() = 0;

            //float dist = toTarget.norm();

            //// Cambio de waypoint
            //if (dist < trigger_radius)
            //{
            //    race.current_point = (race.current_point + 1) % way_points.size();
            //}
            //tasy::log("Point to follow idx:" + std::to_string(race.current_point));

            (void)progress;
        }

        // Ordenar (mayor progreso = primero)
        std::sort(racers.begin(), racers.end(),
            [](const race_data& a, const race_data& b)
            {
                return a.progress > b.progress;
            });

        // Asignar ranking
        int rank = 1;
        for (auto& r : racers)
        {
            auto& race = engine.find_component<race_progress>(r.e);
            race.rank = rank++;
            if (r.e == gm.player) {
                gm.game_loop->ui_mngr->set_ranking(race.rank);
            }
        }
    }

}
