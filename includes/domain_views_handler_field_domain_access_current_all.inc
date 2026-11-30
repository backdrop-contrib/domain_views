<?php

/**
 * @file
 * Interface between domain_views.module and views.module.
 *
 * @ingroup domain_views
 */

/**
 * Field showing whether content is available on the current domain.
 *
 * Content is available when it is assigned to the current domain or sent to
 * all affiliates.
 */
class domain_views_handler_field_domain_access_current_all extends views_handler_field_boolean {

  /**
   * Overrides views_handler_field::query().
   */
  function query() {
    $condition = domain_views_available_condition($this);
    if (!$condition) {
      return;
    }
    list($snippet, $args) = $condition;
    $this->field_alias = $this->query->add_field(NULL, "CASE WHEN $snippet THEN 1 ELSE 0 END", 'domain_access_current_all', array('placeholders' => $args));
  }

}
