#include "RoguelikeTask.h"

#include <utility>

#include "Common/AsstBattleDef.h"
#include "Config/TaskData.h"
#include "Task/ProcessTask.h"

// ------------------ 通用配置及插件 ------------------
#include "Task/Miscellaneous/ScreenshotTaskPlugin.h"
#include "Task/Roguelike/RoguelikeBattleTaskPlugin.h"
#include "Task/Roguelike/RoguelikeConfig.h"
#include "Task/Roguelike/RoguelikeControlTaskPlugin.h"
#include "Task/Roguelike/RoguelikeCustomStartTaskPlugin.h"
#include "Task/Roguelike/RoguelikeDebugTaskPlugin.h"
#include "Task/Roguelike/RoguelikeDifficultySelectionTaskPlugin.h"
#include "Task/Roguelike/RoguelikeFormationTaskPlugin.h"
#include "Task/Roguelike/RoguelikeInvestTaskPlugin.h"
#include "Task/Roguelike/RoguelikeIterateDeepExplorationPlugin.h"
#include "Task/Roguelike/RoguelikeIterateMonthlySquadPlugin.h"
#include "Task/Roguelike/RoguelikeLastRewardTaskPlugin.h"
#include "Task/Roguelike/RoguelikeLevelTaskPlugin.h"
#include "Task/Roguelike/RoguelikeRecruitTaskPlugin.h"
#include "Task/Roguelike/RoguelikeResetTaskPlugin.h"
#include "Task/Roguelike/RoguelikeSettlementTaskPlugin.h"
#include "Task/Roguelike/RoguelikeShoppingTaskPlugin.h"
#include "Task/Roguelike/RoguelikeSkillSelectionTaskPlugin.h"
#include "Task/Roguelike/RoguelikeStageEncounterTaskPlugin.h"
#include "Task/Roguelike/RoguelikeStrategyChangeTaskPlugin.h"

// ------------------ 萨米主题专用配置及插件 ------------------
#include "Config/Roguelike/Sami/RoguelikeCollapsalParadigmConfig.h"
#include "Task/Roguelike/Sami/RoguelikeCollapsalParadigmTaskPlugin.h"
#include "Task/Roguelike/Sami/RoguelikeFoldartalGainTaskPlugin.h"
#include "Task/Roguelike/Sami/RoguelikeFoldartalStartTaskPlugin.h"
#include "Task/Roguelike/Sami/RoguelikeFoldartalUseTaskPlugin.h"

// ------------------ 萨卡兹主题专用配置及插件 ------------------
#include "Task/Roguelike/RoguelikeInputSeedTaskPlugin.h"

// ------------------ 导航相关配置及插件 ------------------
#include "Task/Roguelike/Map/RoguelikeBoskyPassageRoutingTaskPlugin.h"
#include "Task/Roguelike/Map/RoguelikeRoutingTaskPlugin.h"

// ------------------ 界园主题专用配置及插件 ------------------
#include "Task/Roguelike/JieGarden/RoguelikeCoppersTaskPlugin.h"

// ------------------ 黑流树海主题专用配置及插件 ------------------
#include "Task/Roguelike/BlackFlow/BlackFlowCultivationTaskPlugin.h"
#include "Task/Roguelike/BlackFlow/BlackFlowLifecycleTaskPlugin.h"
#include "Task/Roguelike/BlackFlow/BlackFlowMapObservationSource.h"
#include "Task/Roguelike/BlackFlow/BlackFlowMovementTaskPlugin.h"
#include "Task/Roguelike/BlackFlow/BlackFlowNodeTaskPlugin.h"
#include "Task/Roguelike/BlackFlow/BlackFlowRoutingTaskPlugin.h"
#include "Task/Roguelike/BlackFlow/BlackFlowScrapTradeTaskPlugin.h"
#include "Task/Roguelike/BlackFlow/BlackFlowTaskPort.h"

#include "Utils/Logger.hpp"

asst::RoguelikeTask::RoguelikeTask(const AsstCallback& callback, Assistant* inst) :
    InterfaceTask(callback, inst, TaskType),
    m_roguelike_task_ptr(std::make_shared<ProcessTask>(callback, inst, TaskType)),
    m_config_ptr(std::make_shared<RoguelikeConfig>())
{
    LogTraceFunction;

    // m_roguelike_task_ptr->set_ignore_error(true);
    m_control_ptr = m_roguelike_task_ptr->register_plugin<RoguelikeControlTaskPlugin>(m_config_ptr);

    // ------------------ 通用插件 ------------------
    m_roguelike_task_ptr->register_plugin<ScreenshotTaskPlugin>();
    m_roguelike_task_ptr->register_plugin<RoguelikeFormationTaskPlugin>(m_config_ptr, m_control_ptr);
    m_roguelike_task_ptr->register_plugin<RoguelikeResetTaskPlugin>(m_config_ptr, m_control_ptr);
    m_roguelike_task_ptr->register_plugin<RoguelikeSettlementTaskPlugin>(m_config_ptr, m_control_ptr);
    m_invest_ptr = m_roguelike_task_ptr->register_plugin<RoguelikeInvestTaskPlugin>(m_config_ptr, m_control_ptr);

    m_debug_ptr = m_roguelike_task_ptr->register_plugin<RoguelikeDebugTaskPlugin>(m_config_ptr, m_control_ptr);
    m_custom_ptr = m_roguelike_task_ptr->register_plugin<RoguelikeCustomStartTaskPlugin>(m_config_ptr, m_control_ptr);
    const auto shopping_plugin =
        m_roguelike_task_ptr->register_plugin<RoguelikeShoppingTaskPlugin>(m_config_ptr, m_control_ptr);
    shopping_plugin->set_retry_times(0);

    m_roguelike_task_ptr->register_plugin<RoguelikeBattleTaskPlugin>(m_config_ptr, m_control_ptr)
        ->set_retry_times(0)
        .set_ignore_error(true);
    m_roguelike_task_ptr->register_plugin<RoguelikeRecruitTaskPlugin>(m_config_ptr, m_control_ptr)
        ->set_retry_times(2)
        .set_ignore_error(true);

    m_roguelike_task_ptr->register_plugin<RoguelikeSkillSelectionTaskPlugin>(m_config_ptr, m_control_ptr)
        ->set_retry_times(2)
        .set_ignore_error(true);

    const auto encounter_plugin =
        m_roguelike_task_ptr->register_plugin<RoguelikeStageEncounterTaskPlugin>(m_config_ptr, m_control_ptr);
    encounter_plugin->set_retry_times(0);

    m_roguelike_task_ptr->register_plugin<RoguelikeLastRewardTaskPlugin>(m_config_ptr, m_control_ptr);

    m_roguelike_task_ptr->register_plugin<RoguelikeDifficultySelectionTaskPlugin>(m_config_ptr, m_control_ptr);
    m_roguelike_task_ptr->register_plugin<RoguelikeStrategyChangeTaskPlugin>(m_config_ptr, m_control_ptr);

    m_roguelike_task_ptr->register_plugin<RoguelikeIterateMonthlySquadPlugin>(m_config_ptr, m_control_ptr)
        ->set_retry_times(3);
    m_roguelike_task_ptr->register_plugin<RoguelikeIterateDeepExplorationPlugin>(m_config_ptr, m_control_ptr)
        ->set_retry_times(3);

    m_roguelike_task_ptr->register_plugin<RoguelikeLevelTaskPlugin>(m_config_ptr, m_control_ptr);

    // ------------------ 萨米主题专用插件 ------------------
    m_roguelike_task_ptr->register_plugin<RoguelikeFoldartalGainTaskPlugin>(m_config_ptr, m_control_ptr);
    m_foldartal_use_ptr =
        m_roguelike_task_ptr->register_plugin<RoguelikeFoldartalUseTaskPlugin>(m_config_ptr, m_control_ptr);
    m_foldartal_start_ptr =
        m_roguelike_task_ptr->register_plugin<RoguelikeFoldartalStartTaskPlugin>(m_config_ptr, m_control_ptr);
    m_roguelike_task_ptr->register_plugin<RoguelikeCollapsalParadigmTaskPlugin>(m_config_ptr, m_control_ptr);

    // ------------------ 萨卡兹主题专用插件 ------------------
    m_roguelike_task_ptr->register_plugin<RoguelikeInputSeedTaskPlugin>(m_config_ptr, m_control_ptr);

    // ------------------ 导航相关插件 ------------------
    m_roguelike_task_ptr->register_plugin<RoguelikeRoutingTaskPlugin>(m_config_ptr, m_control_ptr);
    m_roguelike_task_ptr->register_plugin<RoguelikeBoskyPassageRoutingTaskPlugin>(m_config_ptr, m_control_ptr);

    // ------------------ 界园主题专用插件 ------------------
    m_roguelike_task_ptr->register_plugin<RoguelikeCoppersTaskPlugin>(m_config_ptr, m_control_ptr);

    // ------------------ 黑流树海主题专用插件 ------------------
    m_blackflow_map_source_ptr = std::make_shared<blackflow::BlackFlowMapObservationSource>();
    m_blackflow_session_ptr = std::make_shared<blackflow::BlackFlowSession>();
    m_blackflow_port_ptr =
        std::make_shared<blackflow::BlackFlowTaskPort>(callback, inst, TaskType, m_blackflow_map_source_ptr);
    encounter_plugin->set_blackflow_session(m_blackflow_session_ptr);
    shopping_plugin->set_blackflow_session(m_blackflow_session_ptr);
    m_roguelike_task_ptr->register_plugin<blackflow::BlackFlowLifecycleTaskPlugin>(
        m_config_ptr,
        m_control_ptr,
        m_blackflow_session_ptr,
        m_blackflow_port_ptr);
    m_roguelike_task_ptr->register_plugin<blackflow::BlackFlowRoutingTaskPlugin>(
        m_config_ptr,
        m_control_ptr,
        m_blackflow_session_ptr,
        m_blackflow_port_ptr);
    m_roguelike_task_ptr->register_plugin<blackflow::BlackFlowMovementTaskPlugin>(
        m_config_ptr,
        m_control_ptr,
        m_blackflow_session_ptr,
        m_blackflow_port_ptr);
    m_roguelike_task_ptr->register_plugin<blackflow::BlackFlowCultivationTaskPlugin>(
        m_config_ptr,
        m_control_ptr,
        m_blackflow_session_ptr,
        m_blackflow_port_ptr);
    m_roguelike_task_ptr->register_plugin<blackflow::BlackFlowScrapTradeTaskPlugin>(
        m_config_ptr,
        m_control_ptr,
        m_blackflow_session_ptr,
        m_blackflow_port_ptr);
    m_roguelike_task_ptr->register_plugin<blackflow::BlackFlowNodeTaskPlugin>(
        m_config_ptr,
        m_control_ptr,
        m_blackflow_session_ptr,
        m_blackflow_port_ptr);
    m_subtasks.emplace_back(m_roguelike_task_ptr);
}

bool asst::RoguelikeTask::run()
{
    bool use_blackflow_map = false;
    {
        std::lock_guard lock(m_run_state_mutex);
        if (m_run_started) {
            Log.warn(__FUNCTION__, "RoguelikeTask is already running");
            return false;
        }
        m_run_started = true;
        use_blackflow_map = get_enable() && m_config_ptr->get_theme() == RoguelikeTheme::BlackFlow &&
                            m_blackflow_map_source_ptr != nullptr;
    }

    const auto finish_run = [&]() noexcept {
        if (use_blackflow_map) {
            m_blackflow_map_source_ptr->release();
        }
        std::lock_guard lock(m_run_state_mutex);
        m_run_started = false;
    };

    try {
        if (use_blackflow_map) {
            std::string error;
            if (!m_blackflow_map_source_ptr->prepare(&error)) {
                Log.error("BlackFlow map perception preparation failed:", error);
                if (m_blackflow_session_ptr != nullptr) {
                    m_blackflow_session_ptr->fail(
                        "perception_port_missing",
                        error.empty() ? "BlackFlow map recognition component failed to initialize" : error,
                        blackflow::FailureDisposition::StopTask);
                    if (m_blackflow_session_ptr->claim_result_report()) {
                        auto info = basic_info_with_what("BlackFlowStrategyResult");
                        info["details"] = m_blackflow_session_ptr->result()->to_json();
                        callback(AsstMsg::SubTaskExtraInfo, info);
                    }
                }
                finish_run();
                return false;
            }
        }
        const bool result = InterfaceTask::run();
        finish_run();
        return result;
    }
    catch (...) {
        finish_run();
        throw;
    }
}

bool asst::RoguelikeTask::set_params(const json::value& params)
{
    LogTraceFunction;
    std::lock_guard lock(m_run_state_mutex);
    if (m_run_started) {
        Log.warn(__FUNCTION__, "RoguelikeTask is running, cannot set params");
        return false;
    }
    if (!m_config_ptr->verify_and_load_params(params)) {
        return false;
    }

    const auto& theme = m_config_ptr->get_theme();
    const auto& mode = m_config_ptr->get_mode();

    const std::string begin_task_name = theme + "@Roguelike@Begin";
    const std::string click_to_start_task_name = theme + "@Roguelike@ClickToStartPoint";
    m_roguelike_task_ptr->set_tasks({ begin_task_name });

    const bool use_continue = m_config_ptr->get_continue_existing_run() && mode != RoguelikeMode::Collectible &&
                                mode != RoguelikeMode::BlackFlowStartRun && mode != RoguelikeMode::CLP_PDS &&
                                mode != RoguelikeMode::FindPlaytime;
    if (use_continue) {
        const std::string themed_continue = theme + "@Roguelike@ContinueResume";
        const std::string continue_task =
            Task.get(themed_continue) != nullptr ? themed_continue : std::string("Roguelike@ContinueResume");
        if (Task.get(continue_task) != nullptr) {
            const std::string abandon_task = theme + "@Roguelike@Abandon";
            const std::string exit_abandon_task = theme + "@Roguelike@ExitThenAbandon";
            const std::string legacy_continue_task = theme + "@Roguelike@Continue";
            auto is_replaced_entry = [&](const std::string& next_name) {
                return next_name == abandon_task || next_name == "Roguelike@Abandon" ||
                       next_name == exit_abandon_task || next_name == "Roguelike@ExitThenAbandon" ||
                       next_name == legacy_continue_task || next_name == "Roguelike@Continue";
            };
            auto apply_continue_override = [&](const std::string& target_task_name, bool append_if_missing) {
                const auto target_task = Task.get(target_task_name);
                if (target_task == nullptr) {
                    return;
                }
                std::vector<std::string> reordered;
                bool inserted = false;
                for (const auto& next_name : target_task->next) {
                    if (is_replaced_entry(next_name)) {
                        if (!inserted) {
                            reordered.push_back(continue_task);
                            inserted = true;
                        }
                        continue;
                    }
                    if (Task.get(next_name) != nullptr) {
                        reordered.push_back(next_name);
                    }
                }
                if (!inserted && append_if_missing) {
                    reordered.push_back(continue_task);
                    inserted = true;
                }
                if (inserted) {
                    m_roguelike_task_ptr->override_next(target_task_name, std::move(reordered));
                }
            };

            apply_continue_override(begin_task_name, true);
            apply_continue_override(click_to_start_task_name, false);
            LogInfo << __FUNCTION__ << "enabled continue_existing_run using" << continue_task;
        }
    }
    else {
        m_roguelike_task_ptr->remove_override_next(begin_task_name);
        if (Task.get(click_to_start_task_name) != nullptr) {
            m_roguelike_task_ptr->remove_override_next(click_to_start_task_name);
        }
    }

    if (mode == RoguelikeMode::Investment) {
        // 刷源石锭模式是否进入第二层
        if (m_config_ptr->get_invest_with_more_score()) {
            // 战斗后奖励默认
            Task.set_task_base(theme + "@Roguelike@DropsFlag", theme + "@Roguelike@DropsFlag_default");
            m_roguelike_task_ptr->set_times_limit("StageTraderInvestCancel", INT_MAX);
            if (theme == RoguelikeTheme::JieGarden) {
                m_roguelike_task_ptr->set_times_limit("StageTraderLeaveConfirm", INT_MAX);
            }
            else {
                m_roguelike_task_ptr->set_times_limit("StageTraderLeaveConfirm", 0, ProcessTask::TimesLimitType::Post);
            }
        }
        else {
            // 战斗后奖励只拿钱
            Task.set_task_base(theme + "@Roguelike@DropsFlag", theme + "@Roguelike@DropsFlag_mode1");
            m_roguelike_task_ptr->set_times_limit("StageTraderInvestCancel", 0);
            m_roguelike_task_ptr->set_times_limit("StageTraderLeaveConfirm", INT_MAX);
        }
    }
    else {
        // 重置战斗后奖励next
        Task.set_task_base(theme + "@Roguelike@DropsFlag", theme + "@Roguelike@DropsFlag_default");
        m_roguelike_task_ptr->set_times_limit("StageTraderInvestCancel", INT_MAX);
        m_roguelike_task_ptr->set_times_limit("StageTraderLeaveConfirm", INT_MAX);
    }

    bool stop_at_final_boss = params.get("stop_at_final_boss", false);
    // 傀影肉鸽3层和5层boss图标一样,禁用
    if (stop_at_final_boss && theme != RoguelikeTheme::Phantom) {
        m_roguelike_task_ptr->set_times_limit(theme + "@Roguelike@StageDreadfulFoe-5", 0);
    }
    else {
        // 重置boss进点
        m_roguelike_task_ptr->set_times_limit(theme + "@Roguelike@StageDreadfulFoe-5", INT_MAX);
    }

    m_roguelike_task_ptr->set_times_limit(theme + "@Roguelike@StartExplore", params.get("starts_count", INT_MAX));
    // 通过 exceededNext 禁用投资系统，进入商店购买逻辑
    m_roguelike_task_ptr->set_times_limit(
        "StageTraderInvestSystem",
        params.get("investment_enabled", true) ? INT_MAX : 0);
    m_roguelike_task_ptr->set_times_limit(
        "StageTraderRefreshWithDice",
        params.get("refresh_trader_with_dice", false) ? INT_MAX : 0);
    // 月度小队不用构想刷新作战节点
    m_roguelike_task_ptr->set_times_limit(
        theme + "@Roguelike@StageRefresh",
        mode == RoguelikeMode::Squad ? 0 : INT_MAX);

    for (const auto& plugin : m_roguelike_task_ptr->get_plugins()) {
        if (const auto& p_ptr = std::dynamic_pointer_cast<AbstractRoguelikeTaskPlugin>(plugin); p_ptr != nullptr) {
            p_ptr->set_enable(p_ptr->load_params(params));
        }
    }

    return true;
}
