cnor_part(cnor_preempt preempt.c)
target_link_libraries(cnor_preempt PUBLIC cnor_stack_task cnor_quantum cnor_scheduler)
target_link_libraries(cnor_preempt PUBLIC lh)
