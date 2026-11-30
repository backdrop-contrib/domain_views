<?php

/**
 * @file
 * Interface between domain_views.module and views.module.
 *
 * @ingroup domain_views
 */

/**
 * Filter for content available on the current domain.
 *
 * Content is available when it is assigned to the current domain or sent to
 * all affiliates. "No" keeps the content that is not available.
 */
class domain_views_handler_filter_domain_access_current_all extends views_handler_filter_boolean_operator {

  /**
   * Overrides views_handler_filter_boolean_operator::query().
   */
  function query() {
    $condition = domain_views_available_condition($this);
    if (!$condition) {
      return;
    }
    list($snippet, $args) = $condition;
    if (empty($this->value)) {
      $snippet = "NOT $snippet";
    }
    $this->query->add_where_expression($this->options['group'], $snippet, $args);
  }

}
